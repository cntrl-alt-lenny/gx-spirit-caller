/* gStaffRollPairGameScript: the script of the pair game with the 3D cards in the credits (Ov021_DealCards). */
#include "game/script_player.h"

extern char gStaffRollPairGameCameraCommands[];
extern char gStaffRollPairGameLightSetCommands[];
extern char gStaffRollPairGameEffectCommands[];
extern char gStaffRollPairGameTheEndSpriteCommands[];
extern char gStaffRollPairGameModel0Commands[];
extern char gStaffRollPairGameModel1Commands[];
extern char gStaffRollPairGameCursorCommands[];
extern char gStaffRollPairGamePairMark0Commands[];
extern char gStaffRollPairGamePairMark1Commands[];
extern char gStaffRollPairGameFirstTileCommands[];
extern char gStaffRollPairGameSharedTileCommands[];
extern char gStaffRollPairGamePicture0Commands[];
extern char gStaffRollPairGamePicture1Commands[];
extern char gStaffRollPairGameModelCommands17[];
extern char gStaffRollPairGameModelCommands18[];
extern char gStaffRollPairGameModelCommands19[];
extern char gStaffRollPairGameModelCommands20[];

struct {
    unsigned int begin;
    ScriptPart parts[25];
    unsigned int end;
} gStaffRollPairGameScript = {
    SCRIPT_BEGIN,
    {
        { gStaffRollPairGameCameraCommands, 1 },
        { gStaffRollPairGameLightSetCommands, 2 },
        { gStaffRollPairGameEffectCommands, 6 },
        { gStaffRollPairGameTheEndSpriteCommands, 5 },
        { gStaffRollPairGameModel0Commands, 3 },
        { gStaffRollPairGameModel1Commands, 3 },
        { gStaffRollPairGameCursorCommands, 3 },
        { gStaffRollPairGamePairMark0Commands, 3 },
        { gStaffRollPairGamePairMark1Commands, 3 },
        { gStaffRollPairGameFirstTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGameSharedTileCommands, 3 },
        { gStaffRollPairGamePicture0Commands, 3 },
        { gStaffRollPairGamePicture1Commands, 3 },
        { gStaffRollPairGameModelCommands17, 3 },
        { gStaffRollPairGameModelCommands18, 3 },
        { gStaffRollPairGameModelCommands19, 3 },
        { gStaffRollPairGameModelCommands20, 3 },
    },
    SCRIPT_END,
};
