/* data_02186a58 is defined here, with an initialiser, so mwcc 2.0 reads
 * p->active through .bss+0 and forms p through the symbol: two pool words. */
#include <nitro/types.h>
typedef struct {
    int active;
    int value;
    short start;
    short end;
    short duration;
    short elapsed;
} FadeState;
FadeState data_02186a58 = {0};
extern float func_020b319c(int x);
extern float func_020b2d2c(float a, float b);
extern float func_020b31e4(float a, float b);
extern int func_020b3168(float x);
extern void func_0208e2f4(volatile u16 *ptr, fx32 a, fx32 brightness);
void func_0200ac60(void) {
    FadeState *p = &data_02186a58;
    int duration;
    int start;
    float ratio;
    if (p->active == 0) return;
    duration = p->duration;
    p->elapsed++;
    if (p->elapsed >= duration) {
        p->active = 0;
        p->value = p->end;
    } else {
        ratio = func_020b2d2c(func_020b319c(p->elapsed), func_020b319c(duration));
        start = p->start;
        p->value = start + func_020b3168(func_020b31e4(ratio, func_020b319c(p->end - start)));
    }
    func_0208e2f4((volatile unsigned short *)0x4000050, 3, p->value);
}
