#include "../game/sequence_player.h"
#include "../game/library_objects.h"

typedef struct {
    unsigned char pad00[0x1c];
    unsigned int count;
    SndSeqArcSeqInfo entries[1];
} SequenceArchive;

void *NNSi_SndSeqArcGetSeqInfo(void *seqArc, int index) {
    SequenceArchive *archive = seqArc;
    SndSeqArcSeqInfo *entry;

    if (index < 0) {
        return 0;
    }
    if ((unsigned int)index >= archive->count) {
        return 0;
    }
    entry = &archive->entries[index];
    if (entry->offset == (unsigned int)-1) {
        entry = 0;
    }
    return entry;
}
