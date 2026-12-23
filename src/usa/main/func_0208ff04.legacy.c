extern int data_021023bc;
extern void func_02093ec4(int ch, void *src, int dst, unsigned int n);
extern void func_020943b0(void *src, int dst, unsigned int n);

void func_0208ff04(void *src, int off, unsigned int n)
{
    if (data_021023bc != -1 && n > 0x1c) {
        func_02093ec4(data_021023bc, src, off + 0x05000000, n);
        return;
    }
    func_020943b0(src, off + 0x05000000, n);
}
