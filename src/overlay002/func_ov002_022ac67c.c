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
extern Font data_02102c90;

extern void func_02001d0c(Font *font, int a, int b);
extern int func_02001e5c(Font *font);
extern void func_02005188(Font *font, const char *text, void *dst, int x, int y, int size);
extern int func_0202b100(int id);
extern unsigned int func_0202b8a8(int id);
extern int func_0202b8f0(int id);
extern int func_0202b920(int id);
extern int func_0202e234(int id);
extern void func_02094504(int value, void *dst, int size);
extern void *func_ov002_021afbc4(void);
extern int func_ov002_022abf88(CardList *list, int index);
extern void func_ov002_022ac610(u8 *dst, int x, int width, u8 *src);

static inline Tile *charBlock(int block) {
    return (Tile *)0x6600000 + block * 256;
}

void func_ov002_022ac67c(CardList *list) {
    int count, i, id;
    Tile *dst, *icons, *digits;
    char text[8];

    if ((int)func_ov002_021afbc4() > 6) count = 6;
    else count = (int)func_ov002_021afbc4();
    func_02001d0c(&data_02102c90, 4, 2);

    i = 0;
    if (count <= 0) return;     /* this and do-while: a for loop does not match */
    dst = charBlock(3) + 122;
    icons = charBlock(4) + 58;
    digits = charBlock(4) + 62;
    do {
        id = func_ov002_022abf88(list, list->first + i);
        switch (list->sort) {
        case 0:
        case 1:
        case 5: {
            int length;
            void *row;       /* dst itself in the calls does not match */
            const int *name = (const int *)func_0202b100(id);

            func_02094504(0, dst, 8 * sizeof(Tile));
            *(int *)text = *name;   /* the first four characters */
            row = dst;
            /* shorten the name until it fits */
            for (length = 4; length >= 1; length--) {
                text[length] = 0;
                func_02005188(&data_02102c90, text, row, 4, 2, 12);
                if (func_02001e5c(&data_02102c90)) break;
            }
            break;
        }
        case 2:
        case 3:
        case 4:
            if (func_0202e234(id)) {
                u8 *icon = icons[list->sort - 2].pixels;
                u8 *digit;
                int x, value;

                func_02094504(0, dst, 8 * sizeof(Tile));
                x = 26;
                value = 0;
                switch (list->sort) {
                case 2:
                    func_ov002_022ac610(dst->pixels, 0, 8, icon);
                    value = func_0202b8f0(id);
                    break;
                case 3:
                    func_ov002_022ac610(dst->pixels, 0, 8, icon);
                    value = func_0202b920(id);
                    break;
                case 4:
                    func_ov002_022ac610(dst->pixels, 6, 8, icon);
                    x = 20;
                    value = func_0202b8a8(id);
                    break;
                }
                digit = (u8 *)digits;
                do {
                    func_ov002_022ac610(dst->pixels, x, 6, digit + value % 10 * sizeof(Tile));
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
