#include "../game/library_objects.h"

/* An animation bank as loaded: the pointers are still offsets. */
typedef struct {
    unsigned short sequenceCount;
    unsigned short unk02;
    int sequences; /* 0x04: from the bank */
    int frames;    /* 0x08 */
    int contents;  /* 0x0c */
    int unk10;
    int extended;  /* 0x14: a block with more data per sequence and frame, 0 if none */
} AnimBankFile;

/* The data of that block; its offsets count from its own start. */
typedef struct {
    unsigned short frameCount;
    unsigned short unk02;
    int unk04;   /* an offset */
    int *frames; /* an offset for each frame */
} ExtendedSequence;

typedef struct {
    unsigned short sequenceCount;
    unsigned short unk02;
    ExtendedSequence *sequences;
} ExtendedBank;

/* Turns the offsets of a loaded animation bank into pointers. */
void NNS_G2dUnpackNAN(void *bank) {
    AnimBankFile *file = (AnimBankFile *)bank;
    unsigned short i, j;
    G2dAnimSequence *sequences;
    char *frames, *contents;

    file->sequences += (int)file;
    file->frames += (int)file;
    file->contents += (int)file;
    sequences = (G2dAnimSequence *)file->sequences;
    frames = (char *)file->frames;
    contents = (char *)file->contents;
    for (i = 0; i < file->sequenceCount; i++) {
        sequences[i].frames = (G2dAnimFrame *)(frames + (int)sequences[i].frames);
        for (j = 0; j < sequences[i].frameCount; j++) {
            sequences[i].frames[j].content = (void *)(contents + (int)sequences[i].frames[j].content);
        }
    }
    if (file->extended != 0) {
        unsigned int sequenceNo;
        int frameNo;
        ExtendedBank *extended;

        file->extended += (int)file;
        extended = (ExtendedBank *)(*(int *)&file->extended + 8); /* past the block header */
        extended->sequences = (ExtendedSequence *)((int)extended->sequences + (int)extended);
        for (sequenceNo = 0; sequenceNo < extended->sequenceCount; sequenceNo++) {
            ExtendedSequence *sequence = &extended->sequences[sequenceNo];

            sequence->unk04 += (int)extended;
            sequence->frames = (int *)((int)sequence->frames + (int)extended);
            /* written out with its own byte offset: a plain for loop compiles differently */
            frameNo = 0;
            if ((unsigned int)frameNo < sequence->frameCount) {
                unsigned int offset = 0;

                do {
                    int *items = sequence->frames;

                    frameNo++;
                    *(int *)((char *)items + offset) += (int)extended;
                    offset += 4;
                } while ((unsigned int)frameNo < sequence->frameCount);
            }
        }
    }
}
