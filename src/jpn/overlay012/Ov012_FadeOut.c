#include "../game/ov012_core.h"

/* Fades both screens out, unless the next scene starts without a fade. */
void Ov012_FadeOut(int white) {
    if (SYSTEM_WORK()->noFade) {
        return;
    }
    func_ov000_021ab660(white, 16);
}
