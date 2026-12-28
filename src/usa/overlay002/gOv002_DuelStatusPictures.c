/* gOv002_DuelStatusPictures: the pictures that Ov002_LoadDuelStatusSprites loads for the duel, each with its place
 * in the object tiles. */
typedef struct {
    const char *path;
    int offset;
} DuelPicture;

extern char gOv002_LpBarPicturePath[];    /* /Duel2D/MOBJ/LP_Bar.LZ5bg */
extern char gOv002_LifePointDigitsPath[];    /* /Duel2D/MOBJ/LP_num.LZ5bg */
extern char gOv002_OperatePicturePath[];    /* /Duel2D/MOBJ/Operate.LZ5bg */
extern char gOv002_BattleNumbersPath[];    /* /Duel2D/MOBJ/BTL_num.LZ5bg */
extern char gOv002_BattleNumbers2Path[];    /* /Duel2D/MOBJ/BTL_num2.LZ5bg */
extern char gOv002_BattleNumber3PicturePath[];    /* /Duel2D/MOBJ/BTL_num3.LZ5bg */
extern char gOv002_WlIconsPicturePath[];    /* /Duel2D/MOBJ/WL_Icons.LZ5bg */
extern char gOv002_WifiIconsPath[];    /* /Duel2D/MOBJ/WF_Icons.LZ5bg */
extern char gOv002_AttentionPicturePath[];    /* /Duel2D/MOBJ/Attention.LZ5bg */
extern char gOv002_MatchMarkPath[];    /* /Duel2D/MOBJ/match_mark.LZ5bg */
extern char gOv002_TurnFramePath[];    /* /Duel2D/MOBJ/Turn_frame_eu.LZ5bg */

const DuelPicture gOv002_DuelStatusPictures[11] = {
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
