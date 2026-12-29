#include "../game/ov002_banner.h"

void Ov002_UpdateDuelBanner(Ov002Banner *banner) {
    switch (banner->mode) {
    case BANNER_NEXT_TURN:
        Ov002_UpdateNextTurnBanner(banner);
        break;
    case BANNER_PHASE:
        Ov002_UpdatePhaseBanner(banner);
        break;
    case BANNER_SURRENDER:
    case BANNER_TIME_0:
    case BANNER_TIME_1:
    case BANNER_TIME_2:
        Ov002_UpdateDuelNotice(banner);
        break;
    case BANNER_PICTURE:
    case BANNER_LEVEL_UP:
        banner->step++;
        break;
    }
}
