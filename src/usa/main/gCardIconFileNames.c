#include "../game/file_names.h"

/* gCardIconFileNames: the names of the kinds of Spell and Trap Cards, for file names
 * (CardText_LoadIconPicture). */
extern char gCardIconFileNameQuick[];    /* "quick" */
extern char gCardIconNameField[];    /* "field" */
extern char gCardIconFileNameEquip[];    /* "equip" */
extern char gCardIconFileNameRitual[];    /* "ritual" */
extern char gCardIconFileNameCounter[];    /* "counter" */
extern char gCardIconFileNamePermanent[];    /* "permanent" */

const char *const gCardIconFileNames[6] = {
    gCardIconFileNameCounter,
    gCardIconNameField,
    gCardIconFileNameEquip,
    gCardIconFileNamePermanent,
    gCardIconFileNameQuick,
    gCardIconFileNameRitual,
};
