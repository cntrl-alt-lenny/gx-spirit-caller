#include "../game/ov000_story.h"

void Ov000_StopEffect(int screen) {
    switch (screen) {
    case 0:
        REG_BLDCNT &= ~BLDCNT_EFFECT;
        break;
    case 1:
        REG_DB_BLDCNT &= ~BLDCNT_EFFECT;
        break;
    }
}
