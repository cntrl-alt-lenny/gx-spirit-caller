#include <nitro/types.h>

typedef struct {
    char pad[0x14];
    unsigned :14;
    unsigned opponent:16;
    unsigned :2;
    unsigned player:16;
    unsigned title:8;
} State;

typedef struct {
    int unk;
    unsigned language:3;
    unsigned :29;
    char pad[0xa34];
    unsigned char local:3;
} Settings;

extern Settings data_02104f4c;
extern char data_02105989[];
extern unsigned char data_ov000_021ba09c[];
extern unsigned char data_ov000_021ba0ac[];
extern unsigned char data_ov000_021ba0b8[];
extern unsigned char data_ov000_021ba0c4[];
extern char *func_02018b94(void);
extern int Task_PostLocked(void *, int, int);
extern int func_ov000_021b1af8(const char *);
extern int func_020ab054(unsigned char *, unsigned char *, int);
extern char *func_020aadf8(char *, const char *);
extern char *func_0202c0c0(int id);
extern void func_0202ae1c(s32);
extern int func_0202b100(int);
extern void func_0202af40(void);
extern void func_0202c334(int);
extern char *func_0202c44c(int);
extern void func_0202c3c8(void);

char *func_ov000_021b1e40(char *src) {
    State *state = (State *)func_02018b94();
    char *dst = (char *)Task_PostLocked((void *)(func_ov000_021b1af8(src) + 0x80), -4, 0);
    char *text;
    int i, j;

    dst[0] = 0;
    i = j = 0;
    while (src[i]) {
        switch (src[i]) {
        case 'P':
            if (!func_020ab054((unsigned char *)&src[i], data_ov000_021ba09c, 13)) {
                if (data_02104f4c.local == data_02104f4c.language)
                    text = data_02105989;
                else
                    text = func_0202c0c0(0x33);
                func_020aadf8(dst + j, text);
                j += func_ov000_021b1af8(text);
                i += 13;
                continue;
            }
            break;
        case 'O':
            if (!func_020ab054((unsigned char *)&src[i], data_ov000_021ba0ac, 9)) {
                func_0202ae1c(data_02104f4c.language);
                text = (char *)func_0202b100(state->opponent);
                func_020aadf8(dst + j, text);
                j += func_ov000_021b1af8(text);
                i += 9;
                func_0202af40();
                continue;
            }
            break;
        case 'Y':
            if (!func_020ab054((unsigned char *)&src[i], data_ov000_021ba0b8, 10)) {
                func_0202ae1c(data_02104f4c.language);
                text = (char *)func_0202b100(state->player);
                func_020aadf8(dst + j, text);
                j += func_ov000_021b1af8(text);
                i += 10;
                func_0202af40();
                continue;
            }
            if (!func_020ab054((unsigned char *)&src[i], data_ov000_021ba0c4, 10)) {
                func_0202c334(data_02104f4c.language);
                text = func_0202c44c(state->title);
                func_020aadf8(dst + j, text);
                j += func_ov000_021b1af8(text);
                i += 10;
                func_0202c3c8();
                continue;
            }
            break;
        }
        dst[j++] = src[i++];
    }
    dst[j] = 0;
    return dst;
}
