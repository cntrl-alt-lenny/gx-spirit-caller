typedef struct {
    char _pad0[0x24];
    int lo;
    int hi;
    int cur;
    char _pad30[0x18];
} obj_t;

typedef obj_t strm_t;
typedef struct Owner Owner;
typedef struct {
    char pad[0x1c];
    Owner *heap;
} State_02006c0c;

typedef struct {
    int f0;
    int f4;
    unsigned short f8;
    unsigned char fa;
    unsigned char fb;
    unsigned char fc;
    unsigned char fd;
    unsigned char fe;
} T_020949f0;

extern char data_020c3e64[];
extern State_02006c0c data_02104e3c;
extern int func_02006b30(void *a, void *b, signed char *c);
extern int func_020070e8(int name, char *pattern);
extern int func_02038a84(strm_t *strm, void *buf, int len);
extern unsigned func_0207d2c4(Owner *p, int alignment);
extern void func_02092800(void *p, int len);
extern void func_0209281c(void *p, int len);
extern void func_020946dc(void *src, void *dst);
extern int func_020947fc(T_020949f0 *p, void *src, int len);
extern void func_020948fc(T_020949f0 *p, int a1, int *a2);
extern int func_02097db0(obj_t *p, int val, int mode);
extern int func_02097efc(int *self);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);

void *func_02006bf0(void *path, int align, int flags) {
    obj_t file;
    signed char name[0x100];
    T_020949f0 ctx;
    int header;
    void *dst;
    int compressed;

    compressed = func_020070e8(func_02006b30(&file, path, name), data_020c3e64) != -1;
    if (compressed) {
        int size = file.hi - file.lo;
        int offset = 4;
        int available;

        func_02038a84(&file, &header, offset);
        func_02092800(&header, offset);
        dst = Task_PostLocked((unsigned)header >> 8, align, flags);
        available = func_0207d2c4(data_02104e3c.heap, offset);
        if (available >= size) {
            void *buf = Task_PostLocked(size, align, flags);
            func_02097db0(&file, 0, 0);
            func_02038a84(&file, buf, size);
            func_02097efc((int *)&file);
            func_020946dc(buf, dst);
            Task_InvokeLocked(buf);
        } else {
            void *buf;
            int n;
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buf = Task_PostLocked(limit, align, flags);
            func_020948fc(&ctx, (int)dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                func_02097db0(&file, offset, 0);
                func_02038a84(&file, buf, n);
                func_02092800(buf, n);
                func_020947fc(&ctx, buf, n);
            }
            func_02097efc((int *)&file);
            Task_InvokeLocked(buf);
        }
        func_0209281c(dst, (unsigned)header >> 8);
        return dst;
    } else {
        int size = file.hi - file.lo;
        void *buf = Task_PostLocked(size, align, flags);
        func_02038a84(&file, buf, size);
        func_02097efc((int *)&file);
        func_0209281c(buf, size);
        return buf;
    }
}
