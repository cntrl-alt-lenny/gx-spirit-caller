#include <nitro/fs.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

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
} State_02006ef0;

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
extern State_02006ef0 data_02104e3c;
extern int func_02006b30(void *a, void *b, signed char *c);
extern int func_020070e8(int name, char *pattern);
extern int func_02038a84(strm_t *strm, void *buf, int len);
extern unsigned func_0207d2c4(Owner *p, int alignment);
extern int func_020947fc(T_020949f0 *p, void *src, int len);
extern void func_020948fc(T_020949f0 *p, int a1, int *a2);
/* The allocator forwards a byte count to NNS_FndAllocFromExpHeapEx and returns a buffer. */
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);

int func_02006ed4(void *path, void *dst, int unused2) {
    obj_t file;
    signed char name[0x100];
    T_020949f0 ctx;
    int header;
    int opened;
    int compressed;

    opened = func_02006b30(&file, path, name);
    if (opened == 0) {
        return 0;
    }
    compressed = func_020070e8(opened, data_020c3e64) != -1;
    if (compressed) {
        int size = file.hi - file.lo;
        int offset = 4;
        int available;

        func_02038a84(&file, &header, offset);
        DC_StoreRange(&header, offset);
        available = func_0207d2c4(data_02104e3c.heap, offset);
        if (available >= size) {
            void *buf = Task_PostLocked(size, offset, 0);
            FS_SeekFile(&file, 0, 0);
            func_02038a84(&file, buf, size);
            FS_CloseFile((int *)&file);
            MI_UncompressLZ8(buf, dst);
            Task_InvokeLocked(buf);
        } else {
            void *buf;
            int n;
            int limit = (unsigned)available > (unsigned)size - 4 ? size - 4 : available;

            buf = Task_PostLocked(limit, 4, 0);
            func_020948fc(&ctx, (int)dst, &header);
            for (; offset < size; offset += n) {
                n = limit <= size - offset ? limit : size - offset;
                FS_SeekFile(&file, offset, 0);
                func_02038a84(&file, buf, n);
                DC_StoreRange(buf, n);
                func_020947fc(&ctx, buf, n);
            }
            FS_CloseFile((int *)&file);
            Task_InvokeLocked(buf);
        }
        DC_StoreRange(dst, (unsigned)header >> 8);
        return (unsigned)header >> 8;
    } else {
        int size = file.hi - file.lo;
        func_02038a84(&file, dst, size);
        FS_CloseFile((int *)&file);
        DC_StoreRange(dst, size);
        return size;
    }
}
