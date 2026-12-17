typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    char _pad0[0x24];
    int lo;
    int hi;
    int cur;
} obj_t;

typedef struct {
    char _pad_00[0x2c];
    int pos;
} strm_t;

typedef struct {
    int field_0, field_4, field_8, field_c, field_10;
    char _pad_14[4];
    int field_18, field_1c;
} Obj_t;

typedef struct {
    u8 *base;
    int field_4;
} Font;

extern void *data_020c3ce0[];
extern int data_02102c7c[];
extern u16 data_02102cc4[];
extern Font data_02102d08[];
extern u8 data_02102d4c[][0x80];
extern u8 data_02103d4c[];

extern void func_02098388(Obj_t *obj);
extern int func_02098038(void *p, void *arg);
extern int func_02097ea4(obj_t *p, int val, int mode);
extern void func_02092904(void *p, int n);
extern int func_02038ad4(strm_t *strm, void *buf, int len);
extern int func_02097ff0(int *self);

u8 *func_020038c0(int code, int size) {
    int len = size * size / 2;
    int index, offset, font;
    int i;
    u8 *buf;
    int file[18];

    if (code >= 0x889f) {
        u8 high = (u16)code >> 8;
        int gap = high >= 0xe0U ? 0x40 : 0;
        index = ((high & 0xff) - 0x88 - gap) * 0xbc + ((u8)code + 0x170) - ((u8)code >> 7);
    } else {
        index = ((u8)((u16)code >> 8) - 0x81) * 0xbc + ((u8)code - 0x40) - ((u8)code >> 7);
    }
    offset = len * index;
    font = size / 2 - 4;
    if (data_02102d08[font].base == 0) {
        for (i = 0; i < 32; i++) {
            if (code == data_02102cc4[i] && data_02103d4c[i] == size) {
                return data_02102d4c[i];
            }
        }
        i = data_02102c7c[3];
        data_02102c7c[3] = (i + 1) % 32;
        data_02102cc4[i] = code;
        data_02103d4c[i] = size;
        func_02098388((Obj_t *)file);
        func_02098038(file, data_020c3ce0[font]);
        func_02097ea4((obj_t *)file, offset, 0);
        buf = data_02102d4c[i];
        func_02092904(buf, 0x80);
        func_02038ad4((strm_t *)file, buf, len);
        func_02097ff0(file);
        return buf;
    }
    return (u8 *)(offset + (unsigned int)data_02102d08[font].base);
}
