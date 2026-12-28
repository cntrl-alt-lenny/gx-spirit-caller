/* NNSi_SndArcLoadSeq: resolve a node via NNS_SndArcGetSeqInfo, load its bank with
 * NNSi_SndArcLoadBank, then dispatch to Snd_GetOrLoadSequence (odd a1) or NNS_SndArcGetFileAddress
 * (even a1), writing the result through an optional out-param.
 */

#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

#include "../game/library_objects.h"
#include "../game/sound.h"

extern int NNSi_SndArcLoadBank(int id, unsigned int flags, SndHeap *heap, int setAddress, void **out);
extern void *Snd_GetOrLoadSequence(int file, SndHeap *heap, int setAddress);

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
