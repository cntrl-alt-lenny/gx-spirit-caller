#include "ov004_wifi.h"

extern char data_ov004_0220b24c[];

extern void func_02098294(CardFile *file);
extern int func_02097f44(void *file, const char *path);
extern int func_02097e1c(void *file, void *dst, int length);
extern int func_02097efc(CardFile *file);
extern void func_020946dc(const void *src, void *dst);

void *func_ov004_021fdb14(const char *path, u32 *size, int align) {
    void *buf;
    CardFile file;
    int len;
    int a;
    void *out;

    func_ov004_021fe6b4(data_ov004_02293a10->pool);
    func_02098294(&file);
    if (!func_02097f44(&file, path)) {
        func_02093b08();
    }
    len = file.bottom - file.top;
    if (size) {
        *size = len;
    }
    a = func_ov004_021fda6c(path, data_ov004_0220b24c, 2) ? -4 : align;
    buf = func_ov004_021ff740(len, a);
    func_02097e1c(&file, buf, len);
    func_02097efc(&file);
    if (a > 0) {
        return buf;
    }
    len = *(u32 *)buf >> 8;
    if (size) {
        *size = len;
    }
    out = func_ov004_021ff740(len, align);
    func_020946dc(buf, out);
    func_ov004_021ff6cc(&buf);
    return out;
}
