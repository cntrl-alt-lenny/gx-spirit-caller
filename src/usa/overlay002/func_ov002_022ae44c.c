typedef struct { unsigned short active; } Menu;
extern struct { int unused; unsigned int pad:3, position:2, rest:27; } gSave;
extern int func_ov002_022ae148(int a);
extern int CardText_HasMore(void);

int func_ov002_022ae44c(Menu *menu, int x, int y) {
    int position, left, top;
    if (menu->active != 0) {
        position = gSave.position;
        left = position % 2 ? 231 : 0;
        top = 171 - (position / 2) * 16;
        if (x >= left && x < left + 25 && y >= top && y < top + 21) return 0;
        if (func_ov002_022ae148(0) != 0) {
            if (x >= left && x < left + 25 && y >= top - 21 && y < top) return 4;
        }
        if (CardText_HasMore() != 0) {
            position = gSave.position;
            top = 16 - (position / 2) * 16;
            if (x >= 231 && x < 256 && y >= top && y < top + 21) return 1;
        }
    } else {
        position = gSave.position;
        left = position % 2 ? 231 : 0;
        top = 171 - (position / 2) * 16;
        if (x >= left && x < left + 25) {
            if (y >= top && y < top + 21) return 2;
            if (y >= top - 21 && y < top) return 3;
        }
    }
    return -1;
}
