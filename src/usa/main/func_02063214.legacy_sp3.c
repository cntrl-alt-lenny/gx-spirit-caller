typedef struct Obj Obj;
struct Obj {
    char pad0[0xc];
    int f0c;
    char pad10[0x10];
    int f20;
    char pad24[8];
    int f2c;
};
extern int data_02101450;
extern int *func_02064c9c(void *p, int a, short b);
extern int func_020615fc(Obj *self, int *other, int a, int b, int c, void *d, int e, int mode);
extern int func_02061504(Obj *self, int a, int b, void *c, int d, int *out);
extern int func_020623c4(Obj *a, int **pp, int b, int c);
extern int func_0206283c(void *self, int b, short c);
extern int func_02062888(int *p);
extern int func_02064194(int *o, void *a, int b);
extern int func_02064364(void *self);
extern int func_020637e0(int *self, int type, unsigned char *data, int len);
extern int func_020634d4(int *o, int kind, unsigned char *p, int len);
extern int func_020a734c(void *a, void *b, int n);

int func_02063214(Obj *self, unsigned char *data, int len, int a, short b) {
    int *entry;
    int out;
    int flag;
    int *e;
    int kind;

    entry = func_02064c9c(self, a, b);
    if (self->f2c != 0) {
        if (func_020615fc(self, entry, a, b, 0, data, len, 0) == 0) {
            return 0;
        }
    }
    if (len > 2 && func_020a734c(data, &data_02101450, 2) == 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (entry == 0) {
        if (func_02061504(self, a, b, data, len, &out) == 0) {
            return 0;
        }
        if (out != 0) {
            return 1;
        }
        if (flag == 0 || data[2] != 1) {
            if (flag == 0 || data[2] != 0x68) {
                if (func_0206283c(self, a, b) == 0) {
                    return 0;
                }
            }
            return 1;
        }
        if (self->f20 == 0) {
            return 1;
        }
        {
            int r = func_020623c4(self, &entry, a, b);
            if (r != 0) {
                if (r != 5) {
                    if (func_0206283c(self, a, b) == 0) {
                        return 0;
                    }
                }
                return 1;
            }
        }
    }
    e = entry;
    if (e[3] == 7) {
        if (flag == 0 || data[2] != 0x68) {
            if (func_02062888(e) == 0) {
                return 0;
            }
        }
        return 1;
    }
    if (flag != 0 && len >= 4) {
        if (func_020a734c(data + 2, &data_02101450, 2) == 0) {
            data += 2;
            len -= 2;
            flag = 0;
        }
    }
    if (flag == 0) {
        if (func_02064194(e, data, len) != 0) return 1;
        return 0;
    }
    kind = data[2];
    if (kind < 0) {
        if (func_02064364(e) != 0) return 1;
        return 0;
    }
    if (kind < 8) {
        if (func_020637e0(e, kind, data, len) != 0) return 1;
        return 0;
    }
    if (func_020634d4(e, kind, data, len) != 0) return 1;
    return 0;
}
