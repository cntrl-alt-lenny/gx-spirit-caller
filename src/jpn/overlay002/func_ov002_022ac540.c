/* Draws the marker next to each card of a sorted list, up to six rows: the
 * short name for the text sorts, or an icon and a number for the value sorts.
 * Each row owns eight tiles of character data on the sub screen. */
typedef unsigned char u8;

typedef struct { u8 pixels[64]; } Tile;

typedef struct {
    char pad0[0x28];
    int first;          /* the card in the top row */
    char pad2c[0x38];
    int sort;
} CardList;

typedef struct Font Font;
extern Font data_02102bb0;

extern void func_02001cec(Font *font, int a, int b);
extern int func_02001e3c(Font *font);
extern void func_0200516c(Font *font, const char *text, void *dst, int x, int y, int size);
extern int func_0202b0ac(int id);
extern unsigned int func_0202b854(int id);
extern int func_0202b89c(int id);
extern int func_0202b8cc(int id);
extern int func_0202e1e0(int id);
extern void func_02094410(int value, void *dst, int size);
extern int func_ov002_021afae4(void);
extern int func_ov002_022abe4c(CardList *list, int index);
extern void func_ov002_022ac4d4(u8 *dst, int x, int width, u8 *src);

static inline Tile *charBlock(int block) {
    return (Tile *)0x6600000 + block * 256;
}

void func_ov002_022ac540(CardList *list) {
    int count, i, id;
    Tile *dst, *icons, *digits;
    char text[8];

    if (func_ov002_021afae4() > 6) count = 6;
    else count = func_ov002_021afae4();
    func_02001cec(&data_02102bb0, 4, 2);

    i = 0;
    if (count <= 0) return;     /* this and do-while: a for loop does not match */
    dst = charBlock(3) + 122;
    icons = charBlock(4) + 58;
    digits = charBlock(4) + 62;
    do {
        id = func_ov002_022abe4c(list, list->first + i);
        switch (list->sort) {
        case 0:
        case 1:
        case 5: {
            int length;
            void *row;       /* dst itself in the calls does not match */
            const int *name = (const int *)func_0202b0ac(id);

            func_02094410(0, dst, 8 * sizeof(Tile));
            *(int *)text = *name;   /* the first four characters */
            row = dst;
            /* shorten the name until it fits */
            for (length = 4; length >= 1; length--) {
                text[length] = 0;
                func_0200516c(&data_02102bb0, text, row, 4, 2, 12);
                if (func_02001e3c(&data_02102bb0)) break;
            }
            break;
        }
        case 2:
        case 3:
        case 4:
            if (func_0202e1e0(id)) {
                u8 *icon = icons[list->sort - 2].pixels;
                u8 *digit;
                int x, value;

                func_02094410(0, dst, 8 * sizeof(Tile));
                x = 26;
                value = 0;
                switch (list->sort) {
                case 2:
                    func_ov002_022ac4d4(dst->pixels, 0, 8, icon);
                    value = func_0202b89c(id);
                    break;
                case 3:
                    func_ov002_022ac4d4(dst->pixels, 0, 8, icon);
                    value = func_0202b8cc(id);
                    break;
                case 4:
                    func_ov002_022ac4d4(dst->pixels, 6, 8, icon);
                    x = 20;
                    value = func_0202b854(id);
                    break;
                }
                digit = (u8 *)digits;
                do {
                    func_ov002_022ac4d4(dst->pixels, x, 6, digit + value % 10 * sizeof(Tile));
                    x -= 6;
                    value /= 10;
                } while (value != 0);
            }
            break;
        case 6:
        case 7:
            break;
        }
        dst += 8;
        i++;
    } while (i < count);
}
