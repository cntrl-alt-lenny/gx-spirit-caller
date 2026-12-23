/* func_ov002_022b1bac: draw one line of the bonus list into its row of the
 * 16-row ring, unless that row already shows it. Returns how many rows the
 * line took (a label too wide for one row continues on the next), or 0 when
 * the line does not apply. */
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct {
    Dims02001e94 size;
    unsigned int width;
    char padc[0x1c];
    const char *rest;           /* the text that did not fit */
    int pad2c[2];
} Text;
typedef struct {
    int pad0[2];
    unsigned int count;
    int padc[6];
    int n;
    int pad28[12];
    int amount;
    int pad5c[14];
    /* The last 16 hold the line each row shows; as an array of their own they do not match. */
    unsigned short cards[0x60 + 16];
} State;
typedef struct {
    unsigned int pad0;
    unsigned int mode:3;
    unsigned int :29;
    unsigned int pad8[0x297];
    unsigned int flags;
} Settings;
typedef struct { char bytes[3]; } Digit;    /* one two-byte character */

extern Settings data_02104f4c;
extern int data_021040ac[];
extern unsigned short data_0210594c[];
extern Text data_02102c90;
extern const char data_ov002_022cc8e0[];
extern const Digit data_ov002_022ca528;

extern void func_02001d0c(Text *text, int columns, int rows);
extern void func_02001d68(int mode);
extern int func_02001e5c(void *text);
extern void func_02001e94(Dims02001e94 *size, unsigned short *dst, int tile, int color);
extern void func_02005088(Text *text, const char *string, char *dst, int x, int y, int font);
extern unsigned int func_02011780(int i);
extern const char *func_0202c0c0(int id);
extern int func_0208de4c(void);
extern int func_0208e0a0(void);
extern void func_02094504(int value, void *dst, int size);
extern int func_020a978c(char *dst, const char *format, ...);
extern int func_ov002_022b03f4(int v);
extern int func_ov002_022b18a0(State *p, int kind);

#define RULE ((data_02104f4c.flags & 0x1f00000) >> 20)

int func_ov002_022b1bac(State *p, int index, int kind)
{
    int rows = 1;
    int color;
    char *dst;
    Digit digit;
    char rateText[256];
    char amountText[256];

    if (kind == 2 && RULE == 0)
        return 0;
    index &= 15;
    if (kind != p->cards[index + 0x60]) {
        if (kind & 0x8000) {
            kind &= 0x7fff;
            index = (index - 1) & 15;
        }
        p->cards[index + 0x60] = kind;
        dst = (char *)func_0208de4c() + 0x40 + index * 0x680;
        func_02001d0c(&data_02102c90, 26, 2);
        func_02094504(0, dst, 0x680);
        if (kind == 1 && RULE == 4) {
            int rate, bonus;
            rate = data_0210594c[0x4c] * 4 + 102;
            bonus = func_02011780(data_021040ac[0x2e9]);
            func_020a978c(rateText, data_ov002_022cc8e0, func_0202c0c0(kind + 0x838), bonus, rate);
            func_02005088(&data_02102c90, rateText, dst, 1, 2, 12);
        } else if (kind == 0x75 && RULE == 1) {
            func_020a978c(amountText, data_ov002_022cc8e0, func_0202c0c0(kind + 0x838), p->amount, data_0210594c[0x40] * 4 + 102);
            func_02005088(&data_02102c90, amountText, dst, 1, 2, 12);
        } else {
            switch (kind) {
            case 1:
                func_02005088(&data_02102c90, func_0202c0c0(kind + 0x838), dst, 1, 2, 12);
                break;
            case 2:
                func_02005088(&data_02102c90, func_0202c0c0(0x8b7), dst, 1, 2, 12);
                break;
            default:
                func_02005088(&data_02102c90, func_0202c0c0(kind + 0x837), dst, 1, 2, 12);
                break;
            }
        }
        color = 0;
        if (kind == 1 || kind == 2)
            color = 3;
        else if (kind == 3 || kind == 0x75)
            color = 4;
        else if (func_ov002_022b03f4(kind - 4))
            color = 2;
        if (!func_02001e5c(&data_02102c90) || data_02102c90.width >= 182 || kind == 1 || kind == 2) {
            func_02001e94(&data_02102c90.size, (unsigned short *)(func_0208e0a0() + index * 128), index * 52 + 2, color);
            index = (index + 1) & 15;
            p->cards[index + 0x60] = kind | 0x8000;
            dst = (char *)func_0208de4c() + 0x40 + index * 0x680;
            func_02094504(0, dst, 0x680);
            if (!func_02001e5c(&data_02102c90))
                func_02005088(&data_02102c90, data_02102c90.rest, dst, 1, 2, 12);
            rows++;
        }
        int value = func_ov002_022b18a0(p, kind);
        if (kind == 1 || kind == 2 || kind == 0x75 || value > 0) {
            int x;
            func_02001d68(0);
            x = 194;
            do {
                digit = data_ov002_022ca528;
                digit.bytes[1] += value % 10;
                func_02005088(&data_02102c90, digit.bytes, dst, x, 2, 12);
                value /= 10;
                x -= 10;
            } while (value != 0);
            func_02001d68(data_02104f4c.mode);
        }
        func_02001e94(&data_02102c90.size, (unsigned short *)(func_0208e0a0() + index * 128), index * 52 + 2, color);
    }
    return rows;
}
