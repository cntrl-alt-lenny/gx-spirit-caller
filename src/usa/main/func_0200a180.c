typedef struct {
    unsigned short s[87];
} Tbl_0200a19c;

extern char data_020b46b8[];
extern int func_020191dc(int a);
extern void func_02009ff8(int a, int b);

void func_0200a180(int a0) {
    Tbl_0200a19c t = *(Tbl_0200a19c *)data_020b46b8;

    func_02009ff8(t.s[func_020191dc(a0)], a0);
}
