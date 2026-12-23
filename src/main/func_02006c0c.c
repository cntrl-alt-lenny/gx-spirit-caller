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

extern char data_020c3f44[];
extern State_02006c0c data_02104f1c;
extern int func_02006b4c(void *a, void *b, signed char *c);
extern int func_02007104(int name, char *pattern);
extern int func_02038ad4(strm_t *strm, void *buf, int len);
extern unsigned func_0207d3ac(Owner *p, int alignment);
extern void func_020928e8(void *p, int len);
extern void func_02092904(void *p, int len);
extern void func_020947d0(void *src, void *dst);
extern int func_020948f0(T_020949f0 *p, void *src, int len);
extern void func_020949f0(T_020949f0 *p, int a1, int *a2);
extern int func_02097ea4(obj_t *p, int val, int mode);
extern int func_02097ff0(int *self);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);

void *func_02006c0c(void *path, int align, int flags) {
    obj_t file;
    signed char name[0x100];
    T_020949f0 ctx;
    int header;
    void *dst;
    int compressed;

    compressed = func_02007104(func_02006b4c(&file, path, name), data_020c3f44) != -1;
    if (compressed) {
        int size = file.hi - file.lo;
        int offset = 4;
        int available;

        func_02038ad4(&file, &header, offset);
        func_020928e8(&header, offset);
        dst = Task_PostLocked((unsigned)header >> 8, align, flags);
        available = func_0207d3ac(data_02104f1c.heap, offset);
        if (available >= size) {
            void *buf = Task_PostLocked(size, align, flags);
            func_02097ea4(&file, 0, 0);
            func_02038ad4(&file, buf, size);
            func_02097ff0((int *)&file);
            func_020947d0(buf, dst);
            Task_InvokeLocked(buf);
        } else {
            void *buf;
            int n;
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buf = Task_PostLocked(limit, align, flags);
            func_020949f0(&ctx, (int)dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                func_02097ea4(&file, offset, 0);
                func_02038ad4(&file, buf, n);
                func_020928e8(buf, n);
                func_020948f0(&ctx, buf, n);
            }
            func_02097ff0((int *)&file);
            Task_InvokeLocked(buf);
        }
        func_02092904(dst, (unsigned)header >> 8);
        return dst;
    } else {
        int size = file.hi - file.lo;
        void *buf = Task_PostLocked(size, align, flags);
        func_02038ad4(&file, buf, size);
        func_02097ff0((int *)&file);
        func_02092904(buf, size);
        return buf;
    }
}
