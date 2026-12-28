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
extern int DwcAp_GetErrorCode(void);
extern int DwcAp_GetCodeForErrorKind(int n);
extern int DwcAp_GetError4Code(void);
extern int DwcAp_GetError5Code(state_b_t *p);
extern int DwcAp_GetConnectErrorCode(Obj *p);

int DwcAp_GetConnectionError(void)
{
    void *p = DwcAp_GetWorkBlock(1);
    int n = DwcAp_GetErrorCode();
    if (n < 4) return DwcAp_GetCodeForErrorKind(n);
    if (n < 5) return DwcAp_GetError4Code();
    if (n == 5) return DwcAp_GetError5Code(p);
    return DwcAp_GetConnectErrorCode(p);
}
