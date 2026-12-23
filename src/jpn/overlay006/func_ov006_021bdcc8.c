typedef struct {
    int cmd;
    int a;
    int b;
} Ov006Msg;

extern char data_ov006_0224f328[];
extern char data_ov006_0225df48[];
extern void Copy32(const void *src, void *dst, int n);
extern int func_ov006_021bdfa4(char *self, int from, int to);
extern int func_ov006_021bca88(char *self, int a, int b);
extern int func_ov006_021bef10(char *self);
extern int func_ov006_021bf198(char *self);
extern int func_020371b8(int a, int b, int c, int d);
extern int func_ov006_021b8d4c(char *p, int a, int b, int c);
extern int func_ov006_021bd5f4(char *self, int sel, int v);
typedef struct {
    int field_00;
    unsigned char _pad_04[0x3c];
    int field_40;
    unsigned char _pad_44[0xc];
    int field_50;
    unsigned char _pad_54[8];
    int field_5c;
    unsigned char _pad_60[0x14];
    int field_74;
} obj_021bbdc0_t;
extern int func_ov006_021bbcb4(obj_021bbdc0_t *p);
extern int func_ov006_021bd758(int *obj);
extern int func_0202bb88(int a);
extern int func_0202bb74(int a, int b);
extern int func_ov006_021b7be0(int unused, int i, int j);
extern int func_ov006_021b7ab0(char *p, int a);
/* These calls pass full words; the matched setters consume their low 16 bits. */
extern int func_ov006_021b7b94(int unused, int idx, int value);
extern int func_ov006_021b7bc0(int unused, int i, int j, int v);
extern int func_ov006_021ca2d4(void *obj, int a, int b);
extern int func_ov006_021ca2e4(void *obj, int a, int b);
extern int func_ov006_021ca158(char *p, int a, int b);

int func_ov006_021bdcc8(char *self) {
    int d = (int)data_ov006_0224f328;
    Ov006Msg msgv;
    Ov006Msg *m = &msgv;
    int ret = 0;
    char *e = data_ov006_0225df48;

    Copy32(self + 0x88, m, 12);
    *(int *)(self + 0x88) = 0;
    *(int *)(self + 0x8c) = 0;
    *(int *)(self + 0x90) = 0;

    switch (m->cmd) {
    case 1: {
        if (m->a != m->b) {
            ret = func_ov006_021bdfa4(self, m->a, m->b);
            if (ret != 0) {
                switch (*(int *)(self + 0x40)) {
                case 1:
                    func_ov006_021bca88(self, 0, 1);
                    func_ov006_021bef10(self);
                    break;
                case 2:
                    func_ov006_021bf198(self);
                    break;
                }
            } else {
                func_020371b8(0x43, -1, 0, 1);
            }
        }
        break;
    }
    case 2:
        func_ov006_021b8d4c((char *)d, m->a, 0, 1);
        if (*(int *)(self + 0x50) != 4) {
            *(int *)(self + 0x5c) = *(int *)(self + 0x50);
        }
        *(int *)(self + 0x50) = 4;
        func_ov006_021bd5f4(self, 4, 0);
        func_ov006_021bbcb4((obj_021bbdc0_t *)self);
        func_ov006_021bd758((int *)self);
        ret = 1;
        *(int *)(self + 0x60) = m->a;
        *(int *)(self + 0x84) = ret;
        break;
    case 3: {
        int i;
        func_0202bb74(m->a, func_0202bb88(m->a) == 0);
        for (i = 0; i < 5; i++) {
            if (func_ov006_021b7be0(d, i, 0) >= 0) {
                func_ov006_021b7ab0((char *)d, i);
                ret = 1;
            }
        }
        break;
    }
    case 4:
        func_ov006_021b7b94(d, *(int *)(self + 0x50), m->a);
        func_ov006_021b7ab0((char *)d, *(int *)(self + 0x50));
        func_ov006_021bd5f4(self, *(int *)(self + 0x50), 0);
        ret = 1;
        break;
    case 5:
        if (m->a < 0) {
            int s = *(int *)(self + 0x50);
            func_ov006_021b7bc0(d, s, 0, -1);
            func_ov006_021b7bc0(d, s, 1, -1);
            func_ov006_021b7bc0(d, s, 2, -1);
            func_ov006_021b7bc0(d, s, 3, -1);
            func_ov006_021b7bc0(d, s, 4, -1);
            func_ov006_021b7bc0(d, s, 5, -1);
            func_ov006_021b7bc0(d, s, 6, -1);
        } else {
            func_ov006_021b7bc0(d, *(int *)(self + 0x50), m->a, m->b);
        }
        func_ov006_021b7ab0((char *)d, *(int *)(self + 0x50));
        func_ov006_021bd5f4(self, *(int *)(self + 0x50), 0);
        ret = 1;
        break;
    case 6:
        func_ov006_021ca2d4(e, 0x322, 0xd);
        func_ov006_021ca2e4(e, 2, 0xe);
        func_ov006_021ca158(e, m->a, m->b);
        break;
    }
    return ret;
}







