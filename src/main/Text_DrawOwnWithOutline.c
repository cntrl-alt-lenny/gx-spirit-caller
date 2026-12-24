typedef union {
    unsigned int raw;
    struct { unsigned int lo:8; unsigned int f_a:4; unsigned int f_b:4; unsigned int flag:1; unsigned int high:4; unsigned int low:4; unsigned int rest:7; } b;
} bitfield_24_t;
typedef struct TextState { char _pad0[0x24]; bitfield_24_t f_24; } obj_t;
typedef void (*DrawGlyph)(int *, int, int, int, int, int);
extern int gTextSettings[];
extern void Text_SetPadding(obj_t *p, unsigned int a, unsigned int b);
extern void Text_Layout(void *, int, int, int, int, int, DrawGlyph);
extern void func_020035e8(int *, int, int, int, int, int);
extern void func_02003400(int *, int, int, int, int, int);
void Text_DrawOwnWithOutline(obj_t *a, int b, int c, int d, int e, int f) {
    unsigned int t;
    int hi;
    
    t = a->f_24.raw;
    hi = (t << 11) >> 28;
    a->f_24.raw = t | 0x10000;
    t = (t << 7) >> 28;
    gTextSettings[4] = 1;
    gTextSettings[1] = t;
    Text_SetPadding(a, 1, 2);
    Text_Layout(a, b, c, d - 1, e - 1, f, func_020035e8);
    Text_SetPadding(a, 1, 1);
    Text_Layout(a, b, c, d - 1, e, f, func_020035e8);
    Text_SetPadding(a, 2, 1);
    Text_Layout(a, b, c, d - 1, e + 1, f, func_020035e8);
    gTextSettings[4] = 0;
    gTextSettings[2] = hi;
    Text_SetPadding(a, 2, 2);
    Text_Layout(a, b, c, d, e, f, func_02003400);
}
