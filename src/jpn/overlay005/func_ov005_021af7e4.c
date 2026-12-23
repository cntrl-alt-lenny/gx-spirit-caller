typedef struct { unsigned int unk_00; unsigned int mode:3; unsigned int rest:29; } GlobalState;
typedef struct { unsigned int a, b; unsigned char pad8[0x14]; struct { unsigned int low8:8; unsigned int :24; }; unsigned char pad20[4]; struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; }; } state_t;
typedef struct { unsigned char pad00[0x20]; unsigned int rows; } View;
extern GlobalState data_02104e6c;
extern state_t data_02102bb0;
extern const void *func_ov005_021af76c(View *p, unsigned int index);
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02003aa0(state_t *a0, int a1, unsigned char *a2, int a3, int a4, int a5);
extern int func_02005488(const void *p, int font);
extern void func_02094410(int value, void *dest, unsigned int size);
extern unsigned int func_020aace8(const unsigned char *s);
static inline unsigned char *vram_at(unsigned int offset) { return (unsigned char *)0x06600000 + offset; }
int func_ov005_021af7e4(View *p, unsigned int index)
{
    const unsigned char *text = func_ov005_021af76c(p, index);
    unsigned char *dest = vram_at(0x1e80);

    func_02094410(0, dest, 0xd000);
    func_02001cec(&data_02102bb0, 2, 2);
    if (data_02104e6c.mode == 0) {
        unsigned int i;
        p->rows = func_020aace8(text) / 2 / 10;
        if (func_020aace8(text) / 2 % 10 != 0)
            p->rows++;
        for (i = 0; i < func_020aace8(text) / 2; i++) {
            func_02003aa0(&data_02102bb0, (text[i * 2] << 8) + text[i * 2 + 1], dest + i * 0x80, 2, 2, 12);
        }
    } else {
        unsigned int j;
        p->rows = func_020aace8(text) / 10;
        if (func_020aace8(text) % 10 != 0)
            p->rows++;
        for (j = 0; j < func_020aace8(text); j++) {
            int character = text[j];
            func_02003aa0(&data_02102bb0, text[j], dest + j * 0x80, (16 - func_02005488(&character, 14)) / 2, 1, 14);
        }
    }
    return 1;
}
