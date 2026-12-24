typedef struct { int pad[19]; int row, alt; int pad54[4]; unsigned int flags[4]; int mode, columns; } State;
typedef struct { int unused; unsigned int mode:3; unsigned int rest:29; } Global;
extern Global gSave;
extern char gOv006_CardStore[];
extern signed char gOv006_LetterJumpAscii[], gOv006_PointsJumpSections[], gOv006_LevelJumpSections[], gOv006_NewJumpSections[];
extern unsigned char gOv006_LetterJumpKana[], data_ov006_021cea2d[];
extern short Ov006_GetSectionStart(char *base, int r, int c, int alt);
extern int Ov006_GetLetterSection(int unused, int key);
extern int Ov006_GetValueOfIcon(int unused0, int kind, int key);
extern int Ov006_GetPopupItem(int *base, int x, int y);

int Ov006_GetPopupChoice(State *base, int x, int y) {
    int value;
    int index;
    int context;

    value = base->columns;
    index = value * y + x;
    switch (base->mode) {
    case 21:
        context = (int)gOv006_CardStore;
        value = gSave.mode
            ? gOv006_LetterJumpAscii[index]
            : (unsigned short)(data_ov006_021cea2d[index * 2] |
                               (gOv006_LetterJumpKana[index * 2] << 8));
        value = Ov006_GetLetterSection(context, value);
        goto validate;
    case 22:
        value = Ov006_GetValueOfIcon((int)base, 3, Ov006_GetPopupItem((int *)base, x, y));
        goto validate;
    case 23:
        value = gOv006_PointsJumpSections[index];
        goto validate;
    case 24:
        value = gOv006_LevelJumpSections[index];
        goto validate;
    case 25:
        value = Ov006_GetValueOfIcon((int)base, 5, Ov006_GetPopupItem((int *)base, x, y));
        goto validate;
    case 26:
        value = Ov006_GetValueOfIcon((int)base, 6, Ov006_GetPopupItem((int *)base, x, y));
        goto validate;
    case 27:
        value = Ov006_GetValueOfIcon((int)base, 7, Ov006_GetPopupItem((int *)base, x, y));
        goto validate;
    case 28:
        value = Ov006_GetValueOfIcon((int)base, 9, Ov006_GetPopupItem((int *)base, x, y));
        goto validate;
    case 29:
        value = gOv006_NewJumpSections[index];
    validate:
        if (value >= 0) {
            if (Ov006_GetSectionStart(gOv006_CardStore, base->row, value, base->alt) < 0)
                value = -1;
        } else {
            value = -1;
        }
        break;
    default:
        value = Ov006_GetPopupItem((int *)base, x, y);
        break;
    }
    if (base->flags[index / 32] & (1U << (index % 32))) value = -1;
    return value;
}
