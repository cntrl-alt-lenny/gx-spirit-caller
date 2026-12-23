extern int func_02063794(void *self, unsigned char *p1, int p2);
extern int func_020636a8(void *self, unsigned char *p, int len);
extern int func_0206369c(void *self, unsigned char *p, int len);
extern int func_020635f0(void *self, unsigned char *p, int len);
extern int func_020635ac(void *self);

int func_020634d4(void *o, int kind, unsigned char *p, int len) {
    unsigned char *body = p + 3;
    int n = len - 3;

    if (kind == 0x64) {
        if (func_02063794(o, body, n) == 0) {
            return 0;
        }
    } else if (kind == 0x65) {
        if (func_020636a8(o, body, n) == 0) {
            return 0;
        }
    } else if (kind == 0x66) {
        if (func_0206369c(o, p, len) == 0) {
            return 0;
        }
    } else if (kind == 0x67) {
        if (func_020635f0(o, body, n) == 0) {
            return 0;
        }
    } else if (kind == 0x68) {
        if (func_020635ac(o) == 0) {
            return 0;
        }
    }
    return 1;
}
