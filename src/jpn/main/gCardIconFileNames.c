#include "../game/card_file_data.h"
#include "../game/file_names.h"

/* gCardIconFileNames: the names of the kinds of Spell and Trap Cards, for file names
 * (CardText_LoadIconPicture). */

const char *const gCardIconFileNames[6] = {
    gCardIconFileNameCounter,
    gCardIconNameField,
    gCardIconFileNameEquip,
    gCardIconFileNamePermanent,
    gCardIconFileNameQuick,
    gCardIconFileNameRitual,
};
