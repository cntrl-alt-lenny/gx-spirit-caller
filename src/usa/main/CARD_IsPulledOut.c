#include "../game/card_service.h"

extern int gCartridgePulledOut;

int CARD_IsPulledOut(void) {
    return gCartridgePulledOut;
}
