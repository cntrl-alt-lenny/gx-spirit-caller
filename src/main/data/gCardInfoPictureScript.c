/* gCardInfoPictureScript: the script that shows a card in the shop (Ov008_ShowCardInfo). */
#include "game/script_player.h"

extern char gCardInfoPictureModel0Commands[];
extern char gCardInfoPictureModel1Commands[];
extern char gCardInfoPictureModel2Commands[];

struct {
    unsigned int begin;
    ScriptPart parts[3];
    unsigned int end;
} gCardInfoPictureScript = {
    SCRIPT_BEGIN,
    {
        { gCardInfoPictureModel0Commands, 3 },
        { gCardInfoPictureModel1Commands, 3 },
        { gCardInfoPictureModel2Commands, 3 },
    },
    SCRIPT_END,
};
