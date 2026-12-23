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

extern void *data_020c3c00[];
extern int data_02102b9c[];
extern u16 data_02102be4[];
extern Font data_02102c28[];
extern u8 data_02102c6c[][0x80];
extern u8 data_02103c6c[];

extern void func_02098294(Obj_t *obj);
extern int func_02097f44(void *p, void *arg);
extern int func_02097db0(obj_t *p, int val, int mode);
extern void func_0209281c(void *p, int n);
extern int func_02038a84(strm_t *strm, void *buf, int len);
extern int func_02097efc(int *self);

u8 *func_020038a0(int code, int size) {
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
    if (data_02102c28[font].base == 0) {
        for (i = 0; i < 32; i++) {
            if (code == data_02102be4[i] && data_02103c6c[i] == size) {
                return data_02102c6c[i];
            }
        }
        i = data_02102b9c[3];
        data_02102b9c[3] = (i + 1) % 32;
        data_02102be4[i] = code;
        data_02103c6c[i] = size;
        func_02098294((Obj_t *)file);
        func_02097f44(file, data_020c3c00[font]);
        func_02097db0((obj_t *)file, offset, 0);
        buf = data_02102c6c[i];
        func_0209281c(buf, 0x80);
        func_02038a84((strm_t *)file, buf, len);
        func_02097efc(file);
        return buf;
    }
    return (u8 *)(offset + (unsigned int)data_02102c28[font].base);
}
