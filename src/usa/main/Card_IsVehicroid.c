#include "game/card_ids.h"

int Card_IsVehicroid(int id) {
    switch (id) {
    case 6739:
    case VEHICROID_CONNECTION_ZONE:
        return 1;
    }
    return 0;
}
