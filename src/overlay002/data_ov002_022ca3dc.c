/* data_ov002_022ca3dc: the palette and the name of each kind of button; Ov002_DrawDialogButton reads the
 * palette. The last word has no name behind it: what it is for is not known. */
typedef struct {
    int palette;
    const char *name;
} ButtonKind;

typedef struct {
    ButtonKind kinds[17];
    int last;
} ButtonKinds;

extern char data_ov002_022cba58[];    /* "_ok" */
extern char data_ov002_022cba5c[];    /* "#_no" */
extern char data_ov002_022cba64[];    /* "#_yes" */
extern char data_ov002_022cba6c[];    /* "_ok_2" */
extern char data_ov002_022cba74[];    /* "_left" */
extern char data_ov002_022cba7c[];    /* "_back" */
extern char data_ov002_022cba84[];    /* "_right" */
extern char data_ov002_022cba8c[];    /* "_space" */
extern char data_ov002_022cba94[];    /* "_result" */
extern char data_ov002_022cba9c[];    /* "_decide" */
extern char data_ov002_022cbaa4[];    /* "#_coin0" */
extern char data_ov002_022cbaac[];    /* "#_coin1" */

const ButtonKinds data_ov002_022ca3dc = {
    {
        { 3, data_ov002_022cba7c },
        { 3, data_ov002_022cba64 },
        { 3, data_ov002_022cba64 },
        { 3, data_ov002_022cba5c },
        { 3, data_ov002_022cba5c },
        { 3, data_ov002_022cba8c },
        { 3, data_ov002_022cbaa4 },
        { 3, data_ov002_022cbaac },
        { 3, data_ov002_022cba94 },
        { 5, data_ov002_022cba58 },
        { 3, data_ov002_022cba6c },
        { 3, data_ov002_022cba7c },
        { 3, data_ov002_022cba7c },
        { 3, data_ov002_022cba9c },
        { 3, 0 },
        { 3, data_ov002_022cba74 },
        { 3, data_ov002_022cba84 },
    },
    3,
};
