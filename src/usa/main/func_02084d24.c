/* data_021a4744 is volatile because the original reloads it at each of three
 * tests; a plain int is CSE'd by both compiler tiers and no longer matches. */
struct Buf { int count; int data[1]; };

extern struct Buf *data_021a4740;
extern volatile int data_021a4744;

extern void func_02084ee0(void);
extern void func_02084ef8(void);
extern void func_020943f8(void *src, void *dst, int size);
extern void func_0209445c(void *src, void *dst, int size);

void func_02084d24(int cmd, void *src, int n)
{
    if (data_021a4740 != 0) {
        if (data_021a4744 != 0) {
            int idx = data_021a4740->count;
            if ((unsigned)(idx + 1 + n) <= 0xc0) {
                data_021a4740->count = idx + 1;
                data_021a4740->data[idx] = cmd;
                if (n == 0) {
                    return;
                }
                func_0209445c(src, &data_021a4740->data[data_021a4740->count], n * 4);
                data_021a4740->count += n;
                return;
            }
        }
        if (data_021a4740->count != 0) {
            func_02084ef8();
        } else if (data_021a4744 != 0) {
            func_02084ee0();
        }
    } else if (data_021a4744 != 0) {
        func_02084ee0();
    }
    *(int *)0x04000400 = cmd;
    func_020943f8(src, (void *)0x04000400, n * 4);
}
