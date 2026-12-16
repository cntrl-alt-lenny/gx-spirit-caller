typedef struct { char _pad_00[0x2c]; int pos; } strm_t;
typedef struct { char _pad0[0x24]; int lo; int hi; int cur; } obj_t;
typedef struct { int field_0; int field_4; int field_8; int field_c; int field_10; char _pad_14[4]; int field_18; int field_1c; } Obj_t;
typedef struct { int offset; int size; } Header;
typedef union { char bytes[0x48]; Obj_t init; obj_t seek; strm_t read; int words[18]; } Stream;
extern int func_02038ad4(strm_t *strm, void *buf, int len);
extern void func_02092904(void *buf, int len);
extern void func_020945f4(void *buf, int value, int len);
extern int func_02097ea4(obj_t *p, int val, int mode);
extern int func_02097ff0(int *self);
extern int func_02098038(void *dst, void *src);
extern void func_02098388(Obj_t *obj);
extern void func_ov010_021b4144(void *arg0, int arg1);
int func_ov010_021b421c(int arg0, Header *buf, int arg2) {
    Stream stream;
    char name[0x20];
    int index;
    int offset;
    int size;

    if (arg0 == 0) index = arg2 << 4;
    else index = (arg2 << 4) + 8;
    func_02098388(&stream.init);
    func_020945f4(name, 0, 0x20);
    func_ov010_021b4144(name, 0);
    func_02098038(&stream, name);
    func_02097ea4(&stream.seek, index, 0);
    func_02092904(buf, 0x200);
    func_02038ad4(&stream.read, buf, 8);
    func_02097ff0(stream.words);

    offset = buf->offset;
    size = buf->size;
    if (size == 0) return 0;

    func_02098388(&stream.init);
    func_020945f4(name, 0, 0x20);
    func_ov010_021b4144(name, arg0 + 1);
    func_02098038(&stream, name);
    func_02097ea4(&stream.seek, offset, 0);
    func_02092904(buf, 0x200);
    func_02038ad4(&stream.read, buf, size);
    func_02097ff0(stream.words);
    return size;
}
