#include "../game/ov015_core.h"

/* callWhen is CALL_ON_RELEASE or CALL_ON_TOUCH. */
void Ov015_SetButtonCallback(TouchButton *button, void (*callback)(int state), int callWhen) {
    button->callback = callback;
    button->callWhen = callWhen;
}
