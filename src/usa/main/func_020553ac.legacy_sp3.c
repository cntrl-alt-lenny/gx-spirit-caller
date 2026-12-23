#include <nitro/types.h>
extern char data_020ffb30[], data_020ffb60[], data_020ffb6c[], data_020ffb98[], data_020ffbb0[], data_020ffbc8[], data_020ffbd4[], data_020ffbe4[];
extern void func_02057fc4(void *a0, void *a1, int unused2);
extern int func_02057ffc(void *ctx, void *buf, char *s);
extern int func_0205ff4c(void *p, char *msg);
extern void func_0206043c(char *dst, char *src, int n);
extern int func_020aae4c(const u8 *a, const u8 *b);
typedef struct State {
    char pad0[0x108];
    int busy;
    char pad1[0x8c];
    int value;
    char pad2[0x3c];
    int status;
    char pad3[0x18];
    char output[0x20];
    int mode;
    char first[0x100];
    char second[0x100];
} State;
int func_020553ac(State **self, int mode, char *first, char *second) {
    State *state;
    char a[0x100];
    char b[0x100];
    char *p;
    if (self == 0 || (state = *self) == 0) return 2;
    if (state->busy != 0) return 0;
    if (state->status == 4) {
        func_0205ff4c(self, data_020ffb30);
        return 2;
    }
    if (first == 0) {
        func_0205ff4c(self, data_020ffb98);
        return 2;
    }
    if (second == 0) {
        func_0205ff4c(self, data_020ffbb0);
        return 2;
    }
    func_0206043c(a, first, 0x100);
    if (*a) {
        p = a;
        do {
            if (*p == '\\') *p = '/';
        } while (*++p);
    }
    func_0206043c(b, second, 0x100);
    if (*b) {
        p = b;
        do {
            if (*p == '\\') *p = '/';
        } while (*++p);
    }
    if (mode == state->mode && func_020aae4c((u8 *)a, (u8 *)state->first) == 0 && func_020aae4c((u8 *)b, (u8 *)state->second) == 0) return 0;
    state->mode = mode;
    func_0206043c(state->first, a, 0x100);
    func_0206043c(state->second, b, 0x100);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffbc8);
    func_02057fc4(self, (char *)state + 0x1f4, mode);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffb60);
    func_02057fc4(self, (char *)state + 0x1f4, state->value);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffbd4);
    func_02057ffc(self, (char *)state + 0x1f4, a);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffbe4);
    func_02057ffc(self, (char *)state + 0x1f4, b);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffb6c);
    return 0;
}


