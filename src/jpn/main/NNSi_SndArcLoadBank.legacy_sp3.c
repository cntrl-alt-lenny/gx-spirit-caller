#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

#include "game/library_objects.h"
#include "../game/sound.h"

extern int LoadSingleWaves(SndWaveArc *waveArc, SndBank *bank, int slot, unsigned int file,
    SndHeap *heap);
extern int Snd_GetOrLoadBank(int file, SndHeap *heap, int setAddress);
extern int NNSi_SndArcLoadWaveArc(int waveArchive, unsigned int flags, SndHeap *heap,
    int setAddress, int *out);
extern void SND_AssignWaveArc(SndBank *bank, int slot, SndWaveArc *waveArc);

/* Gets a bank and its wave archives, loading what flags (SND_LOAD_...) allow; *out gets the
 * address of the bank. Returns 0, or 4 or 5 for a missing bank or wave archive entry, 8 or 9 for
 * a bank or waves that did not load. */
int NNSi_SndArcLoadBank(int bankNo, unsigned int flags, SndHeap *heap, int setAddress, int *out) {
    SoundBankInfo *info = NNS_SndArcGetBankInfo(bankNo);
    int bank;
    int slot;
    int waveArc;
    SoundWaveArcInfo *waveArcInfo;
    int error;

    if (info == 0) {
        return 4;
    }
    if (flags & SND_LOAD_BANK) {
        bank = Snd_GetOrLoadBank(info->fileId, heap, setAddress);
        if (bank == 0) {
            return 8;
        }
    } else {
        bank = NNS_SndArcGetFileAddress(info->fileId);
    }
    for (slot = 0; slot < 4; slot++) {
        if (info->waveArcNo[slot] == 0xffff) {
            continue;
        }
        waveArcInfo = NNS_SndArcGetWaveArcInfo(info->waveArcNo[slot]);
        if (waveArcInfo == 0) {
            return 5;
        }
        error = NNSi_SndArcLoadWaveArc(info->waveArcNo[slot], flags, heap, setAddress, &waveArc);
        if (error != 0) {
            return error;
        }
        if ((waveArcInfo->flags & 1) && (flags & SND_LOAD_WAVES)) {
            if (LoadSingleWaves((SndWaveArc *)waveArc, (SndBank *)bank, slot, waveArcInfo->fileId,
                    heap) == 0) {
                return 9;
            }
        }
        if (bank != 0 && waveArc != 0) {
            SND_AssignWaveArc((SndBank *)bank, slot, (SndWaveArc *)waveArc);
        }
    }
    if (out != 0) {
        *out = bank;
    }
    return 0;
}
