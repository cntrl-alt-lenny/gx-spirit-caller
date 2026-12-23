extern char *GetSystemWork(void);
extern int func_ov000_021b1340(void);
extern void func_ov000_021b2760(void);

typedef struct {
    char pad[0x900];
    unsigned int low : 9;
    unsigned int flags : 2;
    unsigned int high : 21;
} SystemWork;

void func_ov011_021c9f5c(void)
{
    if (func_ov000_021b1340() == 0)
        return;
    if (((SystemWork *)GetSystemWork())->flags & 1) {
        ((SystemWork *)GetSystemWork())->flags &= ~1;
        return;
    }
    func_ov000_021b2760();
}
