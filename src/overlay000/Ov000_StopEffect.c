#include "game/ov000_story.h"

void Ov000_StopEffect(int screen) {
    switch (screen) {
    case SCREEN_MAIN:
        REG_BLDCNT &= ~BLDCNT_EFFECT;
        break;
    case SCREEN_SUB:
        REG_DB_BLDCNT &= ~BLDCNT_EFFECT;
        break;
    }
}
