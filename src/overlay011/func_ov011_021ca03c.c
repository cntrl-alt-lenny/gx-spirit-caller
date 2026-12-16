extern char *GetSystemWork(void);
extern int func_ov000_021b142c(void);
extern void func_ov000_021b284c(void);

typedef struct {
    char pad[0x900];
    unsigned int low : 9;
    unsigned int flags : 2;
    unsigned int high : 21;
} SystemWork;

void func_ov011_021ca03c(void)
{
    if (func_ov000_021b142c() == 0)
        return;
    if (((SystemWork *)GetSystemWork())->flags & 1) {
        ((SystemWork *)GetSystemWork())->flags &= ~1;
        return;
    }
    func_ov000_021b284c();
}
