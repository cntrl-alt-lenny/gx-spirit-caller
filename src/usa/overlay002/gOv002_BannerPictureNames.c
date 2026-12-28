#include "../game/ov002_tables.h"
/* gOv002_BannerPictureNames (24 bytes = 6 pointers). */

extern char gOv002_BannerPictureName0[];
extern char gOv002_BannerPictureName1[];
extern char gOv002_BannerPictureName2[];
extern char gOv002_BannerPictureName_Summon[];
extern char gOv002_BannerPictureNameSpecialSummon[];
extern char gOv002_BannerPictureNameCha[];

char *gOv002_BannerPictureNames[6] = {
    gOv002_BannerPictureName0,
    gOv002_BannerPictureName1,
    gOv002_BannerPictureName2,
    gOv002_BannerPictureName_Summon,
    gOv002_BannerPictureNameSpecialSummon,
    gOv002_BannerPictureNameCha,
};
