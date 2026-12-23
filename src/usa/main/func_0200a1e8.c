typedef struct {
    unsigned short s[87];
} Tbl_0200a204;

extern char data_020b4766[];
extern int func_020191dc(int a);
extern void func_02009ff8(int a, int b);

void func_0200a1e8(int a0) {
    Tbl_0200a204 t = *(Tbl_0200a204 *)data_020b4766;

    func_02009ff8(t.s[func_020191dc(a0)], a0);
}
