#include "game/sound_load.h"
#include "game/sound_mutexes.h"

#include <nitro/os_thread.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>
#include "game/sound.h"
#include "game/hw_registers.h"

/* One pass of the load thread (Sound_RunLoadThread): finishes the requests whose blocks are
 * loaded, then reads the waiting blocks from the card, highest priority first. Returns 1 if there
 * may be more to do.
 *
 * requestFlags is volatile because it is set from outside the loop below: this function clears
 * 0x80 and tests it on every pass, and nothing the loop calls sets it. Sound_LoadArchiveFile and
 * Sound_PrepareBankWaveData, among others, store 0x81 there, and neither takes gSoundLoaderMutex
 * itself. Sound_LoadData and Sound_LoadSoundData take it around resource preparation.
 *
 * Sound_UnlockForWaitingLoad unlocks the mutex itself before it returns 1, so the two early
 * returns after it do not.
 *
 * finishRequest: the original has one copy of this block. */
int Sound_ProcessLoadQueue(void) {
    int i;
    int active = 0;
    int priority = 0;
    SoundLoadRequest *request;

    OS_LockMutex(&gSoundLoaderMutex);
    request = gSoundLoadRequests;
    for (i = 0; i < SOUND_LOAD_REQUEST_COUNT; i++, request++) {
        if (request->soundId != 0 && request->state != SOUND_REQUEST_READY) {
            int wanted = 0;
            active++;
            if (request->loadFlags & SOUND_LOAD_PRIORITY) {
                wanted = 2;
                if (request->loadFlags & SOUND_LOAD_PRIORITY_LOW) {
                    wanted = 1;
                }
            }
            if (wanted > priority) {
                priority = wanted;
            }
            if (Sound_UnlockForWaitingLoad()) {
                return 1;
            }
            if (request->state == SOUND_REQUEST_FAILED) {
                continue;
            }
            if (request->state == SOUND_REQUEST_BANK) {
                int result = Sound_LoadInstrumentWaves(request, request->loadFlags);
                if (result == 0) {
                    continue;
                }
                if (result < 0) {
                    request->state = SOUND_REQUEST_FAILED;
                } else {
finishRequest:
                    request->state = SOUND_REQUEST_READY;
                    active--;
                }
            } else {
                int j;
                for (j = 0; j < 8; j++) {
                    int id = request->fileIds[j];
                    SoundArcBlock *block;
                    if (id == 0xffff) {
                        if (request->bankWork == 0) {
                            goto finishRequest;
                        }
                        request->state = SOUND_REQUEST_BANK;
                        break;
                    }
                    block = request->blocks[j];
                    if (block == 0 && !(request->droppedMask & (1 << j))) {
                        block = Sound_FindArchiveBlock(id);
                    }
                    if (block != 0 && block->state != SOUND_BLOCK_READY) {
                        if (block->state == SOUND_BLOCK_FAILED) {
                            Sound_ReleaseArchiveBlocks(request);
                        }
                        break;
                    }
                }
            }
        }
    }
    if (active <= 0) {
        gSoundLoadState.requestFlags = 0;
        OS_UnlockMutex(&gSoundLoaderMutex);
        return 0;
    } else {
        int completed, count;
        SoundReadSlot *slot;
        SoundArcBlock *block;
        count = 0;
        completed = 0;
        block = 0;
        gSoundLoadState.requestFlags &= ~0x80;
        for (;;) {
            if (Sound_UnlockForWaitingLoad()) {
                return 1;
            }
            if (gSoundLoadState.requestFlags & 0x80) {
                break;
            }
            block = (SoundArcBlock *)NNS_FndGetNextListObject(&gSoundArchiveBlocks, block);
            if (block == 0) {
                if (completed != 0) {
                    break;
                }
                if (count == 0) {
                    if (--priority < 0) {
                        break;
                    }
                }
                count = 0;
                continue;
            }
            if (block->state == SOUND_BLOCK_READY) {
                continue;
            }
            if (block->priority < priority) {
                continue;
            }
            count++;
            switch (block->state) {
            case SOUND_BLOCK_QUEUED:
                block->remaining = block->size;
                block->state = SOUND_BLOCK_WAITING;
            case SOUND_BLOCK_WAITING: {
                SoundReadSlot *freeSlot = Sound_FindFreeLoadSlot(block);
                if (freeSlot == 0) {
                    continue;
                }
                block->slot = freeSlot;
                freeSlot->owner = block;
                freeSlot->priority = block->priority;
                freeSlot->state = SOUND_READ_ACTIVE;
                block->state = SOUND_BLOCK_READING;
            }
            case SOUND_BLOCK_READING:
                slot = block->slot;
                if (slot == 0) {
                    block->state = SOUND_BLOCK_FAILED;
                    block->slot = 0;
                    continue;
                }
                if (slot->state == SOUND_READ_ACTIVE) {
                    int amount = block->remaining;
                    int position = block->size - amount;
                    if (amount != 0) {
                        int lines;
                        if (amount > SOUND_READ_CHUNK) {
                            amount = SOUND_READ_CHUNK;
                            if (position == 0) {
                                /* Negative: may stop at the next multiple of 512 in the card. */
                                amount = -SOUND_READ_CHUNK;
                            }
                        }
                        /* No read on scan lines 183 to 223 of the 263-line frame: the slot
                         * is given back and the block waits for the next pass. */
                        lines = 182 - REG_VCOUNT;
                        if (lines <= -42) {
                            lines += 263;
                        }
                        if (lines < 0) {
                            block->state = SOUND_BLOCK_WAITING;
                            block->slot->owner = 0;
                            block->slot = 0;
                        } else {
                            int result = Sound_ReadArchiveFile(&slot->romBase, block->id,
                                                       SOUND_BLOCK_DATA(block), amount, position,
                                                       block->fileOffset);
                            if (result < 0) {
                                slot->state = SOUND_READ_FAILED;
                            } else {
                                block->remaining -= result;
                                slot->state = SOUND_READ_DONE;
                            }
                        }
                    }
                }
                /* SOUND_READ_FAILED or SOUND_READ_DONE */
                if ((unsigned int)(slot->state + 1) <= 1) {
                    if (slot->state != SOUND_READ_DONE) {
                        block->state = SOUND_BLOCK_FAILED;
                    } else {
                        block->state = SOUND_BLOCK_WAITING;
                        if (block->remaining == 0) {
                            int irq;
                            completed = 1;
                            count--;
                            irq = OS_DisableIrq();
                            block->state = SOUND_BLOCK_READY;
                            if (!(block->id & SOUND_ID_FULL)) {
                                NNS_SndArcSetFileAddress(block->id,
                                                         SOUND_BLOCK_DATA(block));
                            }
                            OS_RestoreIrq(irq);
                        }
                    }
                    block->slot->owner = 0;
                    block->slot = 0;
                }
                break;
            }
        }
    }
    OS_UnlockMutex(&gSoundLoaderMutex);
    return 1;
}
