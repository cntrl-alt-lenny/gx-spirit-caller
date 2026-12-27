/* data_ov002_022ca790: the pictures that Ov002_LoadDuelStatusSprites loads for the duel, each with its place
 * in the object tiles. */
typedef struct {
    const char *path;
    int offset;
} DuelPicture;

extern char data_ov002_022cc938[];    /* /Duel2D/MOBJ/LP_Bar.LZ5bg */
extern char data_ov002_022cc954[];    /* /Duel2D/MOBJ/LP_num.LZ5bg */
extern char data_ov002_022cc970[];    /* /Duel2D/MOBJ/Operate.LZ5bg */
extern char data_ov002_022cc98c[];    /* /Duel2D/MOBJ/BTL_num.LZ5bg */
extern char data_ov002_022cc9a8[];    /* /Duel2D/MOBJ/BTL_num2.LZ5bg */
extern char data_ov002_022cc9c4[];    /* /Duel2D/MOBJ/BTL_num3.LZ5bg */
extern char data_ov002_022cc9e0[];    /* /Duel2D/MOBJ/WL_Icons.LZ5bg */
extern char data_ov002_022cc9fc[];    /* /Duel2D/MOBJ/WF_Icons.LZ5bg */
extern char data_ov002_022cca18[];    /* /Duel2D/MOBJ/Attention.LZ5bg */
extern char data_ov002_022cca38[];    /* /Duel2D/MOBJ/match_mark.LZ5bg */
extern char data_ov002_022cca58[];    /* /Duel2D/MOBJ/Turn_frame_eu.LZ5bg */

const DuelPicture data_ov002_022ca790[11] = {
    { data_ov002_022cc938, 0x2680 },
    { data_ov002_022cc954, 0x2400 },
    { data_ov002_022cca58, 0x0000 },
    { data_ov002_022cc98c, 0x3480 },
    { data_ov002_022cc9a8, 0x3880 },
    { data_ov002_022cc9c4, 0x3b00 },
    { data_ov002_022cc970, 0x3d80 },
    { data_ov002_022cca18, 0x3f80 },
    { data_ov002_022cca38, 0x3280 },
    { data_ov002_022cc9e0, 0x4380 },
    { data_ov002_022cc9fc, 0x4380 },
};
