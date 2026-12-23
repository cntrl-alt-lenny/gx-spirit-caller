typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 canvas[0x20];
    u8 text[0x10];
    void *chars;
    void *task;
} BgText;

typedef struct {
    u8 fontsAndObjText[0x718];
    BgText bgText[2];
} TextWork;

typedef struct {
    u16 width;
    u16 height;
} BgSize;

extern const BgSize data_ov004_02209a48[];
extern TextWork *data_ov004_02293c84;

extern void *func_0208df60(void);
extern void func_0209448c(int value, void *dst, u32 size);
extern void func_ov004_021ff92c(void **chars);
extern void func_ov004_02200aa0(int list, void *task);

void func_ov004_021ff024(BgText *text) {
    func_ov004_02200aa0(1, text->task);
    if (text == &data_ov004_02293c84->bgText[0]) {
        func_0209448c(0, func_0208df60(), data_ov004_02209a48[0].width * data_ov004_02209a48[0].height * 32);
    } else {
        func_0209448c(0, func_0208df60(), data_ov004_02209a48[1].width * data_ov004_02209a48[1].height * 32);
    }
    func_ov004_021ff92c(&text->chars);
}
