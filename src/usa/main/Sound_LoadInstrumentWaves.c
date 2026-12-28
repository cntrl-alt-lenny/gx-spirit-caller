#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>
#include "../game/sound.h"
#include "game/library_objects.h"

extern int SND_GetWaveDataCount(SndWaveArc *waveArc);
extern void Snd_ResetInstrumentCursor(SndInstCursor *cursor, SndBank *bank);
extern int SND_GetNextInstData(SndBank *bank, SndInstData *inst, SndInstCursor *cursor);
extern int SND_GetWaveDataAddress(SndWaveArc *waveArc, int index);
extern void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address);
extern void SND_AssignWaveArc(SndBank *bank, int slot, SndWaveArc *waveArc);

/* Assigns to a loaded bank the wave archives it names. */
static inline int link_refs(int bankNo) {
    SoundBankInfo *info;
    void *bank;
    unsigned int i;

    info = NNS_SndArcGetBankInfo(bankNo);
    if (info == 0) {
        return 0;
    }
    bank = (void *)NNS_SndArcGetFileAddress(info->fileId);
    if (bank == 0) {
        return 0;
    }
    for (i = 0; i < 4; ++i) {
        if (info->waveArcNo[i] != 0xffff) {
            SoundWaveArcInfo *waveArcInfo = NNS_SndArcGetWaveArcInfo(info->waveArcNo[i]);
            if (waveArcInfo != 0) {
                void *waveArc = (void *)NNS_SndArcGetFileAddress(waveArcInfo->fileId);
                if (waveArc == 0) {
                    return 0;
                }
                SND_AssignWaveArc(bank, i, waveArc);
            }
        }
    }
    return 1;
}

/* The steps of a request's SoundBankWork: moves the wave archive head's offset table, lists a
 * block for each wave that the bank's type 1 instruments use from wave archive slot 0, and, once
 * they are read, gives the archive their addresses and links the bank. Returns 1 when done, 0 to
 * be called again, -1 on failure. */
int Sound_LoadInstrumentWaves(SoundLoadRequest *request, int flags) {
    SoundBankWork *work;
    SoundArcBlock **waves;
    SndBank *bank;
    SndWaveArc *waveArc;
    SoundArcBlock *block;
    int now;
    SndInstCursor cursor;
    SndInstData inst;

    if (gSoundLoadState.isDirect != 0) {
        return 1;
    }
    work = request->bankWork;
    now = flags & SOUND_LOAD_NOW;
    if (work == 0) {
        return 1;
    }
    waves = work->waves;
    block = Sound_FindArchiveBlock(work->waveArcFileId);
    if (block == 0) {
        return 0;
    }
    if (block->state != SOUND_BLOCK_READY) {
        return 0;
    }
    waveArc = (SndWaveArc *)SOUND_BLOCK_DATA(block);
    bank = 0;
    if (!(request->steps & (SOUND_BANK_WAVES_LISTED | SOUND_BANK_LINKED | SOUND_BANK_DONE))) {
        block = Sound_FindArchiveBlock(work->bankFileId);
        if (block == 0) {
            return 0;
        }
        if (block->state != SOUND_BLOCK_READY) {
            return 0;
        }
        bank = (SndBank *)SOUND_BLOCK_DATA(block);
    }
    if (!(request->steps & SOUND_BANK_TABLE_MOVED)) {
        /* the offsets move up to make room for the addresses; a 1 behind them says it is done */
        int count = SND_GetWaveDataCount(waveArc);
        int twice = count * 2;
        int bytes = count * 4;
        if (waveArc->waveOffset[twice] == 0) {
            Copy32(waveArc->waveOffset, waveArc->waveOffset + waveArc->waveCount, bytes);
            Fill32(0, waveArc->waveOffset, bytes);
            waveArc->waveOffset[twice] = 1;
        }
        request->steps |= SOUND_BANK_TABLE_MOVED;
    }
    if (!(request->steps & SOUND_BANK_WAVES_LISTED)) {
        int waveArcNo = work->waveArcNo;
        Snd_ResetInstrumentCursor(&cursor, bank);
        while (SND_GetNextInstData(bank, &inst, &cursor)) {
            if (inst.type == 1 && inst.param.waveArcSlot == 0) {
                unsigned int waveNo = inst.param.waveNo;
                if (waveNo >= (unsigned int)work->waveCount) {
                    return -1;
                }
                if (waves[waveNo] == 0) {
                    block = Sound_AcquireWave(waveArc, waveArcNo, waveNo, flags);
                    if (block == 0) {
                        return -1;
                    }
                    waves[waveNo] = block;
                    work->freeSize -= (block->size + 0x3f) & ~0x1f;
                }
            }
        }
        request->steps |= SOUND_BANK_WAVES_LISTED;
        if (!now) {
            return 0;
        }
    }
    if (!(request->steps & SOUND_BANK_LINKED)) {
        int irq = OS_DisableIrq();
        int i;
        int ok;
        for (i = 0; i < work->waveCount; ++i) {
            block = waves[i];
            if (block != 0) {
                if (block->state != SOUND_BLOCK_READY) {
                    OS_RestoreIrq(irq);
                    return 0;
                }
                if (SND_GetWaveDataAddress(waveArc, i) == 0) {
                    SND_SetWaveDataAddress(waveArc, i, (int)SOUND_BLOCK_DATA(block));
                }
            }
        }
        ok = link_refs(work->bankNo);
        if (!ok) {
            OS_RestoreIrq(irq);
            return -1;
        }
        OS_RestoreIrq(irq);
        request->steps |= SOUND_BANK_LINKED | SOUND_BANK_DONE;
    }
    return 1;
}
