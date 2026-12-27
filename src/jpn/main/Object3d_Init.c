/* Allocate and clear one 0x284-byte record for each object. */
#include <nitro/mi.h>

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Object3d_InitFade(void);
extern int  data_02186a20;

typedef struct {
    unsigned short unk00;    /* 0x0 */
    unsigned short unk02;    /* 0x2 */
    unsigned short pad04;    /* 0x4 (pad) */
    unsigned short unk06;    /* 0x6 */
    unsigned int   unk08;    /* 0x8 */
    int            count;   /* 0xc count */
    unsigned int   unk10;   /* 0x10 */
    void          *objects;   /* 0x14 */
} ObjectPool;

extern ObjectPool gObject3dState;

void Object3d_Init(int count) {
    ObjectPool *state = &gObject3dState;
    int size = count * 0x284;
    void *objects;

    state->count = count;
    objects = Task_PostLocked(size, 4, 0);
    state->objects = objects;
    Fill32(0, objects, state->count * 0x284);
    Fill32(0, &data_02186a20, 0x30);
    Object3d_InitFade();

    state->unk00  = 0;
    state->unk06  = 0x40;
    state->unk02  = 0;
    state->unk08  = 0;
    state->unk10 = 0;
}
