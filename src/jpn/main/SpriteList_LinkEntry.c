#include "../game/sprite_list.h"

void SpriteList_LinkEntry(int index, int order, int engine) {
    SpriteQueue *queue;
    short *first;

    switch (engine) {
    case ENGINE_MAIN:
        queue = data_02103c8c[0];
        break;
    case ENGINE_SUB:
        queue = data_02103c8c[1];
        break;
    default:
        queue = 0;
        break;
    }
    /* The original adds the member offsets after scaling the two indices. */
    first = (short *)((char *)queue + order * sizeof(short) + 0xa02);
    *(short *)((char *)queue + index * sizeof(SpriteEntry) + 0x408) = *first;
    *first = (short)index;
}
