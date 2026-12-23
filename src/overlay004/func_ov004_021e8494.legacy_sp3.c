typedef struct {
    unsigned char unk_0[0xec];
} Ov004Buf;

extern int func_ov004_021df130(Ov004Buf *buf);
extern void func_02093bfc(void);
extern void func_ov004_021f83c0(Ov004Buf *buf);

void func_ov004_021e8494(void)
{
    Ov004Buf buf;

    if (func_ov004_021df130(&buf) != 1) {
        func_02093bfc();
    }
    func_ov004_021f83c0(&buf);
}
