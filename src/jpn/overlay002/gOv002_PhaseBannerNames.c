#include "../game/ov002_tables.h"
/* gOv002_PhaseBannerNames (24 bytes = 6 pointers). */

extern char gOv002_PhaseBannerDrawName[];
extern char gOv002_PhaseBannerName1[];
extern char gOv002_PhaseBannerNameM1[];
extern char gOv002_PhaseBannerName_Bp[];
extern char gOv002_PhaseBannerName4[];
extern char gOv002_PhaseBannerNameEnd[];

char *gOv002_PhaseBannerNames[6] = {
    gOv002_PhaseBannerDrawName,
    gOv002_PhaseBannerName1,
    gOv002_PhaseBannerNameM1,
    gOv002_PhaseBannerName_Bp,
    gOv002_PhaseBannerName4,
    gOv002_PhaseBannerNameEnd,
};
