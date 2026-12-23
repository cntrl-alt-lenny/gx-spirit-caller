typedef struct {
    unsigned short s[12];
} Tbl_0200a26c;

extern char data_020b46a0[];
extern char data_020b4688[];
extern void func_02009ff8(int a, int b);

void func_0200a250(int a0) {
    Tbl_0200a26c hi = *(Tbl_0200a26c *)data_020b46a0;
    Tbl_0200a26c lo = *(Tbl_0200a26c *)data_020b4688;

    func_02009ff8(hi.s[a0], lo.s[a0]);
}
