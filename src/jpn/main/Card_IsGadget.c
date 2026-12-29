#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsGadget(int id) {
    switch (id) {
    case GADGET_SOLDIER:
    case GREEN_GADGET:
    case RED_GADGET:
    case YELLOW_GADGET:
        return 1;
    }
    return 0;
}
