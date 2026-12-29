#include "../game/ov002_status_pictures.h"
#include "../game/ov002_strings.h"
/* gOv002_DuelStatusPictures: the pictures that Ov002_LoadDuelStatusSprites loads for the duel, each with its place
 * in the object tiles. */

const Ov002DuelPicture gOv002_DuelStatusPictures[11] = {
    { gOv002_LpBarPicturePath, 0x2680 },
    { gOv002_LifePointDigitsPath, 0x2400 },
    { gOv002_TurnFramePath, 0x0000 },
    { gOv002_BattleNumbersPath, 0x3480 },
    { gOv002_BattleNumbers2Path, 0x3880 },
    { gOv002_BattleNumber3PicturePath, 0x3b00 },
    { gOv002_OperatePicturePath, 0x3d80 },
    { gOv002_AttentionPicturePath, 0x3f80 },
    { gOv002_MatchMarkPath, 0x3280 },
    { gOv002_WlIconsPicturePath, 0x4380 },
    { gOv002_WifiIconsPath, 0x4380 },
};
