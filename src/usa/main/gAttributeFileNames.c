#include "../game/file_names.h"

/* gAttributeFileNames: the names of the attributes, for file names (CardText_LoadAttributePicture). */
extern char gCardFileNameGod[];    /* "god" */
extern char gAttributeNameTrap[];    /* "trap" */
extern char gAttributeFileNameWind[];    /* "wind" */
extern char gAttributeFileNameDark[];    /* "dark" */
extern char gAttributeNameFire[];    /* "fire" */
extern char gAttributeFileNameMagic[];    /* "magic" */
extern char gAttributeFileNameLight[];    /* "light" */
extern char gAttributeFileNameWater[];    /* "water" */
extern char gAttributeFileNameEarth[];    /* "earth" */

const char *const gAttributeFileNames[9] = {
    gAttributeFileNameLight,
    gAttributeFileNameDark,
    gAttributeFileNameWater,
    gAttributeNameFire,
    gAttributeFileNameEarth,
    gAttributeFileNameWind,
    gCardFileNameGod,
    gAttributeFileNameMagic,
    gAttributeNameTrap,
};
