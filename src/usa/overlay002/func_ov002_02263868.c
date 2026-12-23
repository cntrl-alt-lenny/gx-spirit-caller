typedef struct {
    char pad[0xd28];
    unsigned idx;
} Glob;
extern char data_ov002_022cf08c[];
extern Glob data_ov002_022d008c;
extern int func_ov002_021babc8(int self, int idx, int arg);
extern void func_ov002_021df53c(int self, int idx, int v);
extern int func_ov002_021de850(int self, int idx, int a, int b);

int func_ov002_02263868(int self) {
    unsigned i = data_ov002_022d008c.idx;
    while (i <= 4) {
        if (func_ov002_021babc8(self, i, 0xfbd) != 0) {
            char *s = (char *)((self & 1) * 0x868 + (int)data_ov002_022cf08c);
            char *q = s + 0x30;
            q = q + i * 20;
            unsigned w = *(unsigned *)q;
            func_ov002_021df53c(self, i, ((w << 2) >> 24) * 2 + ((w << 18) >> 31));
            func_ov002_021de850(self, i, 0, 0);
            data_ov002_022d008c.idx++;
            return 0;
        }
        i = data_ov002_022d008c.idx + 1;
        data_ov002_022d008c.idx = i;
    }
    return 1;
}
