typedef struct {
    char pad[0x10];
    int f10;
    unsigned char f14, f15, f16;
} Obj;
typedef struct {
    char _pad[0xb];
    unsigned char b_b;
} state_b_t;

extern void *DwcAp_GetWorkBlock(int sel);
extern int func_0203c7f8(void);
extern int func_0203dd98(int n);
extern int func_0203dd90(void);
extern int func_0203dd74(state_b_t *p);
extern int func_0203dc44(Obj *p);

int func_0203dddc(void)
{
    void *p = DwcAp_GetWorkBlock(1);
    int n = func_0203c7f8();
    if (n < 4) return func_0203dd98(n);
    if (n < 5) return func_0203dd90();
    if (n == 5) return func_0203dd74(p);
    return func_0203dc44(p);
}
