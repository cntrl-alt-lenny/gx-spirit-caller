/* func_ov005_021acadc: give a list its icons: their number in each row, the pictures, cells and
 * tiles, and a buffer of 0x60 bytes for each icon of every row that can be seen, and two more. */
typedef unsigned short u16;

typedef struct {
    char pad0[0x16];
    u16 height;
    char pad18[0x24];
    void *buffer;
    int *images;
    void *cells;
    int *tiles;
    char pad4c[0x10];
    u16 unk5c0 : 4;
    u16 icons : 2;
    u16 unk5c6 : 10;
} List;

extern void *Task_PostLocked(int size, int align, int flags);

void func_ov005_021acadc(List *list, int icons, int *images, void *cells, int *tiles) {
    if (icons == 0) return;
    list->icons = icons;
    list->images = images;
    list->cells = cells;
    list->tiles = tiles;
    list->buffer = Task_PostLocked(icons * (0x60 * (list->height * 8 / 16 + 2)), 4, 0);
}
