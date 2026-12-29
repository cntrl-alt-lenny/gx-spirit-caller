#include "../game/system_calls.h"

int Duelist_IsSpirit(int id) {
    switch (id) {
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
        return 1;
    default:
        return 0;
    }
}
