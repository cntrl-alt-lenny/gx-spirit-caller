#include <nitro/types.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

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

extern Settings data_02104e6c;
extern char data_021058a9[];
extern unsigned char data_ov000_021b9fbc[];
extern unsigned char data_ov000_021b9fcc[];
extern unsigned char data_ov000_021b9fd8[];
extern unsigned char data_ov000_021b9fe4[];
extern char *func_02018b60(void);
extern int Task_PostLocked(void *, int, int);
extern int func_ov000_021b1a0c(const char *);
extern char *func_0202c06c(int id);
extern void func_0202adc8(s32);
extern int func_0202b0ac(int);
extern void func_0202aeec(void);
extern void func_0202c2e0(int);
extern char *func_0202c3f8(int);
extern void func_0202c374(void);

char *func_ov000_021b1d54(char *src) {
    State *state = (State *)func_02018b60();
    char *dst = (char *)Task_PostLocked((void *)(func_ov000_021b1a0c(src) + 0x80), -4, 0);
    char *text;
    int i, j;

    dst[0] = 0;
    i = j = 0;
    while (src[i]) {
        switch (src[i]) {
        case 'P':
            if (!strncmp((unsigned char *)&src[i], data_ov000_021b9fbc, 13)) {
                if (data_02104e6c.local == data_02104e6c.language)
                    text = data_021058a9;
                else
                    text = func_0202c06c(0x33);
                strcpy(dst + j, text);
                j += func_ov000_021b1a0c(text);
                i += 13;
                continue;
            }
            break;
        case 'O':
            if (!strncmp((unsigned char *)&src[i], data_ov000_021b9fcc, 9)) {
                func_0202adc8(data_02104e6c.language);
                text = (char *)func_0202b0ac(state->opponent);
                strcpy(dst + j, text);
                j += func_ov000_021b1a0c(text);
                i += 9;
                func_0202aeec();
                continue;
            }
            break;
        case 'Y':
            if (!strncmp((unsigned char *)&src[i], data_ov000_021b9fd8, 10)) {
                func_0202adc8(data_02104e6c.language);
                text = (char *)func_0202b0ac(state->player);
                strcpy(dst + j, text);
                j += func_ov000_021b1a0c(text);
                i += 10;
                func_0202aeec();
                continue;
            }
            if (!strncmp((unsigned char *)&src[i], data_ov000_021b9fe4, 10)) {
                func_0202c2e0(data_02104e6c.language);
                text = func_0202c3f8(state->title);
                strcpy(dst + j, text);
                j += func_ov000_021b1a0c(text);
                i += 10;
                func_0202c374();
                continue;
            }
            break;
        }
        dst[j++] = src[i++];
    }
    dst[j] = 0;
    return dst;
}
