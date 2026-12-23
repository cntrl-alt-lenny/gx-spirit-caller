typedef unsigned char u8;

typedef struct {
    char unk_0[0x48];
} File;

typedef struct {
    int f0;
    unsigned short *f4;
    void *f8, *fc, *f10;
    int f14;
    u8 f18;
} Input;

typedef struct {
    char unk_0[0x2c];
    u8 image[0x1b118];
    u8 *imagePtr;
} ParentWork;

extern ParentWork *data_ov004_02293c48;

extern void func_02098388(File *file);
extern int func_02098038(void *file, const char *name);
extern int func_02097ff0(File *file);
extern unsigned int func_020a2bf0(File *file);
extern int func_020a2784(File *file, void *header, unsigned int size);
extern int func_020a2418(Input *in, u8 *file);

int func_ov004_021fb664(Input *in) {
    File file;
    File *p;
    int result = 0;

    if (in->f0 == 0) {
        p = 0;
    } else {
        func_02098388(&file);
        if (!func_02098038(&file, (const char *)in->f0)) {
            return 0;
        }
        p = &file;
    }
    if (func_020a2bf0(p)) {
        data_ov004_02293c48->imagePtr = data_ov004_02293c48->image;
        if (data_ov004_02293c48->imagePtr != 0 &&
            func_020a2784(p, data_ov004_02293c48->imagePtr, 0x10000) &&
            func_020a2418(in, data_ov004_02293c48->imagePtr)) {
            result = 1;
        }
    }
    if (p == &file) {
        func_02097ff0(&file);
    }
    return result;
}
