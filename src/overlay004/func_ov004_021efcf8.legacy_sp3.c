/* func_ov004_021efcf8: draw the connection error screen's text: pick the
 * message that belongs to the error code, then write the code's number and
 * the message on the text canvas of BG0. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BgText BgText;

typedef struct {
    u32 *offsets;
    u8 *data;
} MessageFile;

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} TextArea;

extern const u8 data_ov004_022095b8[];
extern const TextArea data_ov004_022095c0;
extern const u16 data_ov004_022095c8[][2];
extern const u16 data_ov004_022095ca[][2];
extern const u16 data_ov004_0220ad34[];
extern MessageFile *data_ov004_02293b5c;
extern int data_ov004_02293bc0;

extern void func_020aeda4(u16 *dst, int size, const u16 *format, ...);
extern int func_ov004_021e3924(void);
extern u8 func_ov004_021e78d0(void);
extern void func_ov004_021e78e0(int *status, int *linkType);
extern u16 *func_ov004_021e7f04(MessageFile *file, u32 id);
extern void func_ov004_021fedac(BgText *text);
extern void func_ov004_021fee8c(BgText *text, int x, int y, int width, int height, int color, int flags, u16 *str);
extern void func_ov004_021feec4(BgText *text, int x, int y, int color, int pitch, u16 *str, int font);
extern BgText *func_ov004_021ff18c(int engine, int font);

void func_ov004_021efcf8(void) {
    u16 number[10];
    int linkType;
    int message;
    BgText *text;
    u16 *str;
    int x;
    int y;

    func_ov004_021e78e0(0, &linkType);

    if (data_ov004_02293bc0 >= -20099) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -20100) {
        message = 2;
    } else if (data_ov004_02293bc0 >= -20101) {
        message = 19;
    } else if (data_ov004_02293bc0 >= -20107) {
        message = 2;
    } else if (data_ov004_02293bc0 >= -20108) {
        message = 18;
    } else if (data_ov004_02293bc0 >= -20109) {
        message = 2;
    } else if (data_ov004_02293bc0 >= -20110) {
        message = 3;
    } else if (data_ov004_02293bc0 >= -20999) {
        message = 2;
    } else if (data_ov004_02293bc0 >= -22999) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -23999) {
        message = 19;
    } else if (data_ov004_02293bc0 >= -49999) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -50002) {
        message = 7;
    } else if (data_ov004_02293bc0 >= -50003) {
        message = 5;
    } else if (data_ov004_02293bc0 >= -50098) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -50099) {
        if (linkType == 2) {
            message = 5;
        } else {
            message = 7;
        }
    } else if (data_ov004_02293bc0 >= -51098) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -51099) {
        if (linkType == 2) {
            message = 5;
        } else {
            message = 8;
        }
    } else if (data_ov004_02293bc0 >= -51102) {
        message = 9;
    } else if (data_ov004_02293bc0 >= -51103) {
        message = 5;
    } else if (data_ov004_02293bc0 >= -51199) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -51299) {
        message = 20;
    } else if (data_ov004_02293bc0 >= -51302) {
        message = 21;
    } else if (data_ov004_02293bc0 >= -51303) {
        message = 4;
    } else if (data_ov004_02293bc0 >= -51999) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -52002) {
        message = 10;
    } else if (data_ov004_02293bc0 >= -52003) {
        message = 22;
    } else if (data_ov004_02293bc0 >= -52099) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -52103) {
        message = 11;
    } else if (data_ov004_02293bc0 >= -52199) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -52203) {
        message = 11;
    } else if (data_ov004_02293bc0 >= -52299) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -52399) {
        message = 2;
    } else if (data_ov004_02293bc0 >= -52999) {
        message = 0;
    } else if (data_ov004_02293bc0 >= -53299) {
        message = 2;
    } else {
        message = 0;
    }

    text = func_ov004_021ff18c(0, data_ov004_022095b8[func_ov004_021e78d0()]);
    str = func_ov004_021e7f04(data_ov004_02293b5c, message);
    func_020aeda4(number, 8, data_ov004_0220ad34, -data_ov004_02293bc0);
    y = data_ov004_022095ca[func_ov004_021e78d0()][0];
    x = data_ov004_022095c8[func_ov004_021e78d0()][0];
    func_ov004_021feec4(text, x, y, 2, 10, number, 0);
    func_ov004_021fee8c(text, data_ov004_022095c0.x, data_ov004_022095c0.y, data_ov004_022095c0.width,
                        data_ov004_022095c0.height, 2, func_ov004_021e3924(), str);
    func_ov004_021fedac(text);
}
