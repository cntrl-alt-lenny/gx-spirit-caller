/* Keep the initialiser so that the compiler emits both references to the fade state. */
#include <nitro/types.h>

typedef struct {
    int active;
    int value;
    short start;
    short end;
    short duration;
    short elapsed;
} FadeState;
FadeState gObject3dFade = { 0 };
extern float _fflt(int x);
extern float _fdiv(float a, float b);
extern float _fmul(float a, float b);
extern int _ffix(float x);
extern void G2x_SetPlaneBrightness(volatile u16 *ptr, fx32 a, fx32 brightness);

void Object3d_UpdateFade(void) {
    FadeState *fade = &gObject3dFade;
    int duration;
    int start;
    float ratio;

    if (fade->active == 0) {
        return;
    }
    duration = fade->duration;
    fade->elapsed++;
    if (fade->elapsed >= duration) {
        fade->active = 0;
        fade->value = fade->end;
    } else {
        ratio = _fdiv(_fflt(fade->elapsed), _fflt(duration));
        start = fade->start;
        fade->value = start + _ffix(_fmul(ratio, _fflt(fade->end - start)));
    }
    G2x_SetPlaneBrightness((volatile unsigned short *)0x4000050, 3, fade->value);
}
