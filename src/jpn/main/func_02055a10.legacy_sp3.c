#include <nitro/types.h>
extern char data_020ffb30[], data_020ffb60[], data_020ffb6c[], data_020ffc24[], data_020ffc34[], data_020ffc40[], data_020ffc50[];
extern void func_02057fc4(void *a0, void *a1, int unused2);
extern int func_02057ffc(void *ctx, void *buf, char *s);
extern void func_0205ff4c(void *p, char *msg);
extern void func_0206043c(char *dst, char *src, int n);
typedef struct State {
    char pad0[0x108];
    int busy;
    char pad1[0x8c];
    int value;
    char pad2[0x3c];
    int status;
} State;
int func_02055a10(State **self, int mode, char *path) {
    State *state;
    char a[0x401];
    char *p;
    if (self == 0 || (state = *self) == 0) return 2;
    if (state->busy != 0) return 0;
    if (state->status == 4) {
        func_0205ff4c(self, data_020ffb30);
        return 2;
    }
    if (path == 0) {
        func_0205ff4c(self, data_020ffc24);
        return 2;
    }
    func_0206043c(a, path, 0x401);
    if (*a) {
        p = a;
        do {
            if (*p == '\\') *p = '/';
        } while (*++p);
    }
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffc34);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffb60);
    func_02057fc4(self, (char *)state + 0x1f4, state->value);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffc40);
    func_02057fc4(self, (char *)state + 0x1f4, mode);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffc50);
    func_02057ffc(self, (char *)state + 0x1f4, a);
    func_02057ffc(self, (char *)state + 0x1f4, data_020ffb6c);
    return 0;
}
