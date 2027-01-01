#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>
#include "game/sound.h"

extern void Sound_FreeBlockLocked(struct SoundArcBlock *block);
struct FndHeapHead;
extern unsigned int Heap_GetLargestAlignedSpace(struct FndHeapHead *heap, int alignment);
extern int NNS_FndGetTotalFreeSizeForExpHeap(struct FndHeapHead *heap);

/* For a wave archive whose waves are loaded one by one: queues (or reads, with SOUND_LOAD_NOW)
 * its head and makes the request's SoundBankWork. Returns the head's block, or 0. In direct mode
 * it only assigns the archive to the bank and returns the file's address. */
void *Sound_PrepareBankWaveData(SoundLoadRequest *request, int bankNo, int waveArcNo, int flags) {
    SoundArcBlock *head;
    unsigned short count;
    SoundBankInfo *bankInfo;
    SoundWaveArcInfo *waveArcInfo;
    int fileId;
    int size;
    int direction;
    int allocSize;
    SoundArcBlock *work;
    int bankFileId;
    int needed;
    int priority;
    int id;

    if (gSoundLoadState.isDirect) {
        bankInfo = NNS_SndArcGetBankInfo(bankNo);
        if (!bankInfo) {
            return 0;
        }
        waveArcInfo = NNS_SndArcGetWaveArcInfo(waveArcNo);
        if (!waveArcInfo) {
            return 0;
        }
        Sound_AssignWaveArchive(bankInfo, waveArcInfo);
        return NNS_SndArcGetFileAddress(waveArcInfo->fileId);
    }
    if (flags & SOUND_LOAD_PRIORITY) {
        direction = -1;
        priority = 2;
        if (flags & SOUND_LOAD_PRIORITY_LOW) {
            priority = 1;
        }
    } else {
        priority = 0;
        direction = 1;
    }
    bankInfo = NNS_SndArcGetBankInfo(bankNo);
    if (!bankInfo) {
        return 0;
    }
    bankFileId = bankInfo->fileId;
    waveArcInfo = NNS_SndArcGetWaveArcInfo(waveArcNo);
    if (!waveArcInfo) {
        return 0;
    }
    fileId = waveArcInfo->fileId;
    count = gSoundWaveArcEntries[waveArcNo].waveCount;
    head = Sound_FindArchiveBlock(fileId);
    if (head) {
        head->refs++;
    } else {
        size = count * 4 + 0x3c;
        allocSize = size + count * 4 + 4;
        head = Sound_AllocateArchiveBlock(gSoundArchiveHeap, allocSize + SOUND_BLOCK_HEADER_SIZE,
                                          direction << 5);
        if (!head) {
            return 0;
        }
        DC_FlushRange(head, allocSize + 0x40);
        head->id = fileId;
        head->slot = 0;
        head->refs = 1;
        head->fileOffset = 0;
        head->priority = priority;
        head->type = SOUND_BLOCK_TYPE_WAVEARC_HEAD;
        head->size = size;
        head->state = SOUND_BLOCK_QUEUED;
        *(int *)(SOUND_BLOCK_DATA(head) + allocSize - sizeof(int)) = 0;     /* the last word */
        if (flags & SOUND_LOAD_NOW) {
            if (Sound_ReadArchiveFile(0, fileId, SOUND_BLOCK_DATA(head), size, 0, 0) != size) {
                return 0;
            }
            head->state = SOUND_BLOCK_READY;
            NNS_SndArcSetFileAddress(fileId, SOUND_BLOCK_DATA(head));
        }
        NNS_FndAppendListObject(&gSoundArchiveBlocks, head);
    }
    /* SOUND_ID_FULL with SOUND_KIND_BANK_WORK; the meaning of 0xf0000 is not known. */
    id = gSoundLoadState.soundId | 0x86f0000;
    work = Sound_FindArchiveBlock(id);
    if (work) {
        work->refs++;
    } else {
        size = count * 4 + 0x34;
        needed = size + gSoundBankFreeSizesIn32ByteUnits[bankNo] * 32 + SOUND_BLOCK_HEADER_SIZE;
        work = 0;
        if (flags & SOUND_LOAD_IF_SPACE) {
            if (Heap_GetLargestAlignedSpace(gSoundArchiveHeap, 0x20) >= (unsigned int)needed) {
                work = Sound_AllocateArchiveBlock(gSoundArchiveHeap, size, direction << 5);
            }
        } else {
            if ((unsigned int)NNS_FndGetTotalFreeSizeForExpHeap(gSoundArchiveHeap) >=
                (unsigned int)needed) {
                work = Sound_AllocateArchiveBlock(gSoundArchiveHeap, size, direction << 5);
            }
        }
        if (!work) {
            head->refs--;
            if (!head->refs) {
                Sound_FreeBlockLocked(head);
            }
            return 0;
        }
        DC_FlushRange(work, size);
        work->id = id;
        work->slot = 0;
        work->refs = 1;
        work->fileOffset = 0;
        work->priority = priority;
        work->type = SOUND_BLOCK_TYPE_SMALL;
        work->size = size;
        work->state = SOUND_BLOCK_READY;
        Fill32(0, SOUND_BLOCK_DATA(work), size - SOUND_BLOCK_HEADER_SIZE);
        ((SoundBankWork *)work)->waveCount = count;
        ((SoundBankWork *)work)->bankNo = bankNo;
        ((SoundBankWork *)work)->waveArcNo = waveArcNo;
        ((SoundBankWork *)work)->bankFileId = bankFileId;
        ((SoundBankWork *)work)->waveArcFileId = fileId;
        ((SoundBankWork *)work)->freeSize = gSoundBankFreeSizesIn32ByteUnits[bankNo] << 5;
        ((SoundBankWork *)work)->unk20 = 0;
        NNS_FndAppendListObject(&gSoundArchiveBlocks, work);
        request->steps = 0;
        request->retries = 8;
    }
    request->bankWork = (SoundBankWork *)work;
    gSoundLoadState.requestFlags = 0x81;
    Sound_AddBlockReference(head);
    return head;
}
