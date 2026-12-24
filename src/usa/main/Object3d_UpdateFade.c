/* data_02186978 is defined here, with an initialiser, so mwcc 2.0 reads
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
FadeState data_02186978 = {0};
extern float _fflt(int x);
extern float _fdiv(float a, float b);
extern float _fmul(float a, float b);
extern int _ffix(float x);
extern void func_0208e2f4(volatile u16 *ptr, fx32 a, fx32 brightness);
void Object3d_UpdateFade(void) {
    FadeState *p = &data_02186978;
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
        ratio = _fdiv(_fflt(p->elapsed), _fflt(duration));
        start = p->start;
        p->value = start + _ffix(_fmul(ratio, _fflt(p->end - start)));
    }
    func_0208e2f4((volatile unsigned short *)0x4000050, 3, p->value);
}
