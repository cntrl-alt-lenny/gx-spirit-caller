typedef unsigned short u16;
typedef struct { u16 f0,f2,f4,f6,f8,fa; } Box;
typedef struct { u16 x,y; unsigned char w,h; } Rect;
typedef struct { int a,b,c; int start, selected, count; char pad18[8]; unsigned char entries[68]; int active, choice; } State;
typedef struct { int a,b,c,d,e,f,mode; } Other;
typedef struct { Rect rect; u16 f6, f8; } Record;
typedef struct { u16 f0, value, f4, f6; } Entry;
typedef struct {
    unsigned int unused;
    unsigned int language:3;
    unsigned int rest:29;
    char pad8[0xa70];
    Entry records[256];
} Settings;
extern Other data_ov005_021b1d4c;
extern int data_ov017_021b8570;
extern Settings data_02104f4c;
extern Record data_ov017_021b816c;
extern Record data_ov017_021b8176;
extern int func_ov005_021aaea8(void *o);
extern int func_ov017_021b2ce4(Rect *r);
extern void func_ov017_021b405c(int a0, int a1, int a2, u16 a3, int A, int B, int C);
extern void func_ov017_021b4090(int a1, int a2, int a3, Box *src, int dx, int dy);
extern void func_ov017_021b44d4(int x, int flags, int code, int pal, int width);
int func_ov017_021b4df8(State *s) {
    Record *button;
    int hit, pal, y, i;
    Other *other = &data_ov005_021b1d4c;
    int draw = (int)&data_ov017_021b8570;
    if (s->count > 5) {
        pal = 0; if (other->mode == 2) pal = 1;
        func_ov017_021b405c(draw, 2, pal, 0xe8, 15, 1, 1);
        pal = 0; if (other->mode == 3) pal = 1;
        func_ov017_021b405c(draw, 3, pal, 0xe8, 0x6c, 1, 1);
        pal = 0; if (other->mode == 1) pal = 1;
        func_ov017_021b405c(draw, 4, pal, 0xe8, func_ov005_021aaea8(other), 1, 1);
    }
    pal = -1; if (s->active) pal = 1;
    func_ov017_021b405c(draw, 0, pal, 0x85, s->selected * 24 + 12, 1, 1);
    i = 0;
    y = 17;

    while (i < (s->count > 5 ? 5 : s->count)) {
        u16 code;
        pal = 1;
        code = ((s->start + 1 + i) % 7) * 14 + 0x288;
        if (i == s->selected) pal = 2;
        if (s->b == 2) {
            func_ov017_021b44d4(24, y, code, pal, 192);
            func_ov017_021b44d4(0xb8 + (data_02104f4c.language != 0) * 8, y, (u16)(((s->start + 1 + i) % 7) * 12 + 0x2ea), pal, 64);
            if (data_02104f4c.records[s->entries[s->start + i]].value)
                func_ov017_021b405c(draw, 0x1c, 0, 9, y, 1, 1);
        } else {
            func_ov017_021b44d4(4, y, code, pal, 224);
        }
        y += 24; i++;
    }
    y = data_02104f4c.language == 0 ? 0x14 : 0x13;
    button = &data_ov017_021b816c;
    hit = 0;
    if (func_ov017_021b2ce4(&button->rect)) { s->choice = 0; hit = 1; }
    func_ov017_021b4090(draw, y, hit, (Box *)button, -1, -1);
    if (func_ov017_021b2ce4(&data_ov017_021b8176.rect)) s->choice = 1;
    if (s->active) func_ov017_021b4090(draw, 11, -1, (Box *)(&data_ov017_021b816c + s->choice), -1, -1);
    return 1;
}
