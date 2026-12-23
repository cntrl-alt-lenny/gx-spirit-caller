#include "ov004_wifi.h"

extern char data_ov004_0220b4ac[];

extern void func_02098388(CardFile *file);
extern int func_02098038(void *file, const char *path);
/* its definition has an unused fourth parameter the original does not load */
extern int func_02097f10(void *file, void *dst, int length);
extern int func_02097ff0(CardFile *file);
extern void func_020947d0(const void *src, void *dst);

void *func_ov004_021fdd74(const char *path, u32 *size, int align) {
    void *buf;
    CardFile file;
    int len;
    int a;
    void *out;

    func_ov004_021fe914(data_ov004_02293c70->pool);
    func_02098388(&file);
    if (!func_02098038(&file, path)) {
        func_02093bfc();
    }
    len = file.bottom - file.top;
    if (size) {
        *size = len;
    }
    a = func_ov004_021fdccc(path, data_ov004_0220b4ac, 2) ? -4 : align;
    buf = func_ov004_021ff9a0(len, a);
    func_02097f10(&file, buf, len);
    func_02097ff0(&file);
    if (a > 0) {
        return buf;
    }
    len = *(u32 *)buf >> 8;
    if (size) {
        *size = len;
    }
    out = func_ov004_021ff9a0(len, align);
    func_020947d0(buf, out);
    func_ov004_021ff92c(&buf);
    return out;
}
