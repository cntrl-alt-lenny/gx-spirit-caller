extern char *GetSystemWork(void);
extern void func_02013a6c(int *dst);
extern void func_02013b18(int *dst);
extern void func_02013c30(int *dst);
extern void func_02013e18(int *o);
extern void func_02014038(int *o);
extern void func_02014280(int *o);
extern void func_02014444(int *o);
extern void func_020145fc(int *o);
extern void func_020147e0(int *o);
extern void func_020148ec(int *o);
extern void func_02014af4(int *o);
extern void func_02014bc0(char *o);
extern void func_02014c08(int *o);
extern void func_02014e38(int *o);
extern void func_0201515c(int *o);
extern void func_020152b8(int *o);
extern void func_02015460(int *o);
extern void func_02015604(int *o);
extern void func_020157a0(int *o);
extern void func_02015940(int *o);
extern void func_02015adc(int *o);
extern void func_02015dcc(int *o);
extern void func_02015f48(int *o);
extern void func_02016178(void *o);
extern void func_0201629c(void *o);
extern void func_020163cc(void *o);
extern void func_020165d8(void *o);
extern void func_0201678c(void *o);
extern void func_0201699c(void *o);
extern void func_02016b2c(void *o);
extern void func_02016ca4(void *o);
extern void func_02016fe4(void *o);
extern void func_0201726c(void *o);
extern void func_020175f8(void *o);
extern void func_02017854(void *o);
extern void func_02017a64(int *dst);
extern void func_02017ac8(void *o);
extern void func_02017bac(void *o);
extern void func_02017ce4(int *o);
extern void func_02017dbc(void *self);
extern void func_02017e74(void *o);
extern void func_02018138(int *dst);
extern void func_0201819c(int *o);
extern void func_02018324(void *o);
/* The existing assembly wrapper declares void; this caller passes its object in r0. */
extern void func_0201867c(int *o);
struct Flags { unsigned int low : 2; unsigned int again : 1; };
void func_02018694(int *o) {
    char *sw = GetSystemWork();
    int saved = *(int *)(sw + 0x918);
    *(unsigned int *)(sw + 0x8e0) |= 4;
    *(int *)(sw + 0x918) = 10;
    while (((struct Flags *)(sw + 0x8e0))->again) {
        *(unsigned int *)(sw + 0x8e0) &= ~4;
        switch (*(unsigned int *)(sw + 0x91c)) {
        case 1: func_02013a6c(o); break;
        case 2: func_02013b18(o); break;
        case 3: func_02013c30(o); break;
        case 4: func_02013e18(o); break;
        case 5: func_02014038(o); break;
        case 6: func_02014280(o); break;
        case 7: func_02014444(o); break;
        case 8: func_020145fc(o); break;
        case 9: func_020147e0(o); break;
        case 10: func_020148ec(o); break;
        case 11: func_02014af4(o); break;
        case 12: func_02014bc0((char *)o); break;
        case 13: func_02014c08(o); break;
        case 14: func_02014e38(o); break;
        case 15: func_0201515c(o); break;
        case 16: func_020152b8(o); break;
        case 17: func_02015460(o); break;
        case 18: func_02015604(o); break;
        case 19: func_020157a0(o); break;
        case 20: func_02015940(o); break;
        case 21: func_02015adc(o); break;
        case 22: func_02015dcc(o); break;
        case 23: func_02015f48(o); break;
        case 24: func_02016178(o); break;
        case 25: func_0201629c(o); break;
        case 26: func_020163cc(o); break;
        case 27: func_020165d8(o); break;
        case 28: func_0201678c(o); break;
        case 29: func_0201699c(o); break;
        case 30: func_02016b2c(o); break;
        case 31: func_02016ca4(o); break;
        case 32: func_02016fe4(o); break;
        case 33: func_0201726c(o); break;
        case 34: func_020175f8(o); break;
        case 35: func_02017854(o); break;
        case 36: func_02017a64(o); break;
        case 37: func_02017ac8(o); break;
        case 38: func_02017bac(o); break;
        case 39: func_02017ce4(o); break;
        case 40: func_02017dbc(o); break;
        case 41: func_02017e74(o); break;
        case 42: func_02018138(o); break;
        case 43: func_0201819c(o); break;
        case 44: func_02018324(o); break;
        case 45: func_0201867c(o); break;
        }
    }
    if (*(int *)(sw + 0x918) == 0) {
        if (*(int *)(sw + 0x818) != 0) {
            *(unsigned int *)(sw + 0x900) |= 0x10000000;
        }
    }
    if (*(int *)(sw + 0x918) == 10) {
        *(int *)(sw + 0x918) = saved;
    }
}


