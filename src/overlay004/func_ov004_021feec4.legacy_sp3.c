typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 lo;
    u16 defaultIndex;
} FontInfo;

typedef struct {
    FontInfo *info;
    u32 pad;
    u16 isSplit;
    u16 unitSize;
} Font;

typedef struct {
    Font fonts[1];
} TextWork;

typedef struct {
    s8 left;
    u8 width;
    s8 advance;
} CharWidths;

extern TextWork *data_ov004_02293c84;

extern u16 func_02080114(Font *font, u32 key);
extern void *func_020800b8(Font *font, u32 index);
extern void func_ov004_021fef8c(void *dst, int x, int y, int color, u16 ch, int fontNo);

static inline CharWidths *GetWidths(Font *font, u16 ch) {
    u16 index = func_02080114(font, ch);
    if (index == 0xffff) {
        index = font->info->defaultIndex;
    }
    return func_020800b8(font, index);
}

void func_ov004_021feec4(void *dst, int x, int y, int color, int pitch, const u16 *str, int fontNo) {
    while (*str != 0) {
        Font *font = &data_ov004_02293c84->fonts[fontNo];
        CharWidths *w = GetWidths(font, *str);
        int width = font->isSplit ? w->left + w->width : w->advance;
        func_ov004_021fef8c(dst, x + ((pitch - width) >> 1), y, color, *str, fontNo);
        x += pitch;
        str++;
    }
}
