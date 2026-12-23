typedef struct {
    unsigned short unk_00;
    unsigned short unk_02;
} Ov004Result;

typedef void (*Ov004Callback)(int code, void *arg);

extern Ov004Callback data_ov004_02293c64;
extern char data_ov004_0220b3f0[];
extern void func_ov004_021fcc10(int value);
extern void func_ov004_021fbaa4(void);
extern int func_ov004_021fc510(void);

void func_ov004_021fc544(Ov004Result *result)
{
    if (result->unk_02 != 0) {
        func_ov004_021fcc10(result->unk_02);
        func_ov004_021fbaa4();
        return;
    }
    if (func_ov004_021fc510() != 0) {
        return;
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b3f0);
    }
    func_ov004_021fbaa4();
}
