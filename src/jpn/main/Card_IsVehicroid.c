#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsVehicroid(int id) {
    switch (id) {
    case SUPER_VEHICROID_JUMBO_DRILL:
    case VEHICROID_CONNECTION_ZONE:
        return 1;
    }
    return 0;
}
