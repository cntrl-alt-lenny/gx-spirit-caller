typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad00[0x10];
    u16 x;
    u16 y;
    u8 pad14[5];
    u8 height;
    u8 width;
    u8 kind;
} Ov004Cursor;

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Ov004Rect;

extern Ov004Cursor *data_ov004_02293c28;
extern u8 data_ov004_02209884[];

void func_ov004_021f7350(int mode, Ov004Rect *rect) {
    rect->left = data_ov004_02293c28->x;
    rect->right = rect->left + 0xc;
    switch (mode) {
    case 0:
        break;
    case 1:
        rect->top = data_ov004_02293c28->y + data_ov004_02293c28->width;
        rect->bottom = rect->top + data_ov004_02209884[data_ov004_02293c28->kind];
        break;
    case 2:
        rect->top = data_ov004_02293c28->y - 0xd;
        rect->bottom = data_ov004_02293c28->y;
        break;
    case 3:
        rect->top = data_ov004_02293c28->y + data_ov004_02293c28->height;
        rect->bottom = rect->top + 0xd;
        break;
    case 4:
        rect->top = data_ov004_02293c28->y;
        rect->bottom = rect->top + data_ov004_02293c28->height;
        break;
    }
}
