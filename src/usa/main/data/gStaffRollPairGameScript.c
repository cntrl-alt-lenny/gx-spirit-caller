/* gStaffRollPairGameScript: the script of the pair game with the 3D cards in the credits (Ov021_DealCards). */
#include "../../game/script_lists.h"
#include "../../game/script_objects.h"

extern unsigned int gStaffRollPairGameTheEndSpriteCommands[];
extern unsigned int gStaffRollPairGameModel0Commands[];
extern unsigned int gStaffRollPairGameModel1Commands[];
extern unsigned int gStaffRollPairGameCursorCommands[];
extern unsigned int gStaffRollPairGamePairMark0Commands[];
extern unsigned int gStaffRollPairGamePairMark1Commands[];
extern unsigned int gStaffRollPairGameFirstTileCommands[];
extern unsigned int gStaffRollPairGameSharedTileCommands[];
extern unsigned int gStaffRollPairGamePicture0Commands[];
extern unsigned int gStaffRollPairGamePicture1Commands[];
extern unsigned int gStaffRollPairGameModelCommands17[];
extern unsigned int gStaffRollPairGameModelCommands18[];
extern unsigned int gStaffRollPairGameModelCommands19[];
extern unsigned int gStaffRollPairGameModelCommands20[];

ScriptList25 gStaffRollPairGameScript = {
    {
        SCRIPT_BEGIN,
        {
            { gStaffRollPairGameCameraCommands, OBJECT_CAMERA },
            { gStaffRollPairGameLightSetCommands, OBJECT_LIGHTS },
            { gStaffRollPairGameEffectCommands, OBJECT_EFFECT },
            { gStaffRollPairGameTheEndSpriteCommands, OBJECT_SPRITE },
            { gStaffRollPairGameModel0Commands, OBJECT_3D },
            { gStaffRollPairGameModel1Commands, OBJECT_3D },
            { gStaffRollPairGameCursorCommands, OBJECT_3D },
            { gStaffRollPairGamePairMark0Commands, OBJECT_3D },
            { gStaffRollPairGamePairMark1Commands, OBJECT_3D },
            { gStaffRollPairGameFirstTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGameSharedTileCommands, OBJECT_3D },
            { gStaffRollPairGamePicture0Commands, OBJECT_3D },
            { gStaffRollPairGamePicture1Commands, OBJECT_3D },
            { gStaffRollPairGameModelCommands17, OBJECT_3D },
            { gStaffRollPairGameModelCommands18, OBJECT_3D },
            { gStaffRollPairGameModelCommands19, OBJECT_3D },
            { gStaffRollPairGameModelCommands20, OBJECT_3D },
        },
        SCRIPT_END,
    },
};
