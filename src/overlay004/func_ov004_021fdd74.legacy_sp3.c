typedef unsigned int u32;

typedef struct {
    u32 unk_00[9];
    u32 top;
    u32 bottom;
    u32 unk_2c[7];
} File;

typedef struct {
    char unk_00[0x84];
    void *pool;
} Work;

extern Work *data_ov004_02293c70;
extern char data_ov004_0220b4ac[];

extern void *func_ov004_021fe914(void *pool);
extern void func_02098388(File *file);
extern int func_02098038(File *file, const char *path);
extern void func_02093bfc(void);
extern int func_ov004_021fdccc(const char *path, const char *suffix, int len);
extern void *func_ov004_021ff9a0(int size, int align);
/* its definition has an unused fourth parameter the original does not load */
extern int func_02097f10();
extern int func_02097ff0(File *file);
extern void func_020947d0(const void *src, void *dst);
extern void func_ov004_021ff92c(void **ptr);

void *func_ov004_021fdd74(const char *path, u32 *size, int align) {
    void *buf;
    File file;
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
