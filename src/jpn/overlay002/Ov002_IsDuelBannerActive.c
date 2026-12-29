#include "../game/ov002_banner.h"

int Ov002_IsDuelBannerActive(Ov002Banner *banner) {
    return banner->mode != BANNER_NONE;
}
