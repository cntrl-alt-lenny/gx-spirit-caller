/* Loads the bank of a sequence from the sound archive and, with bit 0 of `flags`, the sequence too;
 * without it, `out` gets the address of a sequence that is already loaded. Returns 0, or the number
 * of the step that failed (2 no such sequence, 6 loading it failed). */

#include "game/sound_files.h"
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

#include "game/library_objects.h"
#include "game/sound.h"

int NNSi_SndArcLoadSeq(int sequence, int flags, SndHeap *heap, int setAddress, SndSeqFile **out) {
    SoundSeqInfo *n = NNS_SndArcGetSeqInfo(sequence);
    if (n == 0) {
        return 2;
    }
    int result = NNSi_SndArcLoadBank(n->bankNo, flags, heap, setAddress, 0);
    if (result != 0) {
        return result;
    }
    SndSeqFile *val;

    if (flags & 1) {
        val = Snd_GetOrLoadSequence(n->fileId, heap, setAddress);
        if (val == 0) {
            return 6;
        }
    } else {
        val = NNS_SndArcGetFileAddress(n->fileId);
    }
    if (out != 0) {
        *out = val;
    }
    return 0;
}
