#include "../game/ov006_core.h"

int Ov006_GetSecondsLeft(ListPage *page) {
    return (Ov006_GetFramesLeft(page) + 59) / 60;
}
