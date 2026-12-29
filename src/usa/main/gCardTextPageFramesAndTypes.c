#include "../game/card_file_data.h"
#include "../game/card_tables.h"

/* gCardTextPageFramesAndTypes: the pictures of an animation, one for every four ticks; -1 shows none
 * (CardText_DrawPageIndicator). Behind them stand the names of the types of monsters; no code that uses these is
 * known. */

const FramesAndTypes gCardTextPageFramesAndTypes = {
    { { 0, 0, 0, 0, 1, 2, 3, 4, 5, -1, -1, 5, 4, 3, 2, 1, 0, 0, 0, 0 } },
    {
        gMonsterTypeNameDragon,
        gMonsterTypeNameUndead,
        gMonsterTypeNameDevil,
        gMonsterTypeNameFrame,
        gMonsterTypeName_Kairyu,
        gMonsterTypeNameRock,
        gMonsterTypeNameMachine,
        gMonsterTypeNameFish,
        gMonsterTypeNameDino,
        gMonsterTypeNameInsect,
        gMonsterTypeName_Beast,
        gMonsterTypeNameBeastW,
        gMonsterTypeNamePlant,
        gMonsterTypeName_Aqua,
        gMonsterTypeNameWarrior,
        gMonsterTypeName_Bird,
        gMonsterTypeName_Angel,
        gMonsterTypeNameWizard,
        gMonsterTypeName_Thunder,
        gMonsterTypeNameReptile,
        gCardFileNameGod,
    },
};
