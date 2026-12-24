/* Object3d_Init — mul-index init: store id, post a task, Fill32 the buffer, clear fields.
   f_c is stored then RELOADED for the second arg0*0x284 (arg0 reg dead) -> read s->f_c. */

#include <nitro/mi.h>

extern void *Task_PostLocked(int size, int align, int flags);
extern void Object3d_InitFade(void);
extern int  data_02186b00;

typedef struct {
    unsigned short f0;    /* 0x0 */
    unsigned short f2;    /* 0x2 */
    unsigned short f4;    /* 0x4 (pad) */
    unsigned short f6;    /* 0x6 */
    unsigned int   f8;    /* 0x8 */
    int            f_c;   /* 0xc id */
    unsigned int   f10;   /* 0x10 */
    void          *f14;   /* 0x14 task */
} S8;

extern S8 gObject3dState;

void Object3d_Init(int id)
{
    S8 *s = &gObject3dState;
    int n = id * 0x284;
    void *t;

    s->f_c = id;
    t = Task_PostLocked(n, 4, 0);
    s->f14 = t;
    Fill32(0, t, s->f_c * 0x284);
    Fill32(0, &data_02186b00, 0x30);
    Object3d_InitFade();

    s->f0  = 0;
    s->f6  = 0x40;
    s->f2  = 0;
    s->f8  = 0;
    s->f10 = 0;
}
