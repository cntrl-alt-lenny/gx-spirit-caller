struct Buf { int count; int data[1]; };

extern struct Buf *data_021a4740;
extern int data_021a4744;

extern void func_02084ee0(void);
extern void func_020943f8(void *src, void *dst, int size);

void func_02084ef8(void)
{
    struct Buf *b;
    int n;
    if (data_021a4744 != 0) {
        func_02084ee0();
    }
    b = data_021a4740;
    if (b == 0) {
        return;
    }
    n = b->count;
    if (n == 0) {
        return;
    }
    func_020943f8(b->data, (void *)0x04000400, n * 4);
    data_021a4740->count = 0;
}
