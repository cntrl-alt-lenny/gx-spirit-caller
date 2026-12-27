/* func_0203d4d4: if p->f0==5 and p->f2!=0, set base[0xd14] by p->f8
 * (13->1,15->2,17->3,else 4); if p->f0==7, tail func_0203d34c(p->f4).
 * base = DwcAp_GetWorkBlock(0x10).
 */
extern char *DwcAp_GetWorkBlock(int sel);
extern void func_0203d34c(void *rec);

typedef struct {
    short f0;   /* ldrsh [r4]    */
    short f2;   /* ldrsh [r4,#2] */
    void *f4;   /* ldr   [r4,#4] */
    int   f8;   /* ldr   [r4,#8] */
} Obj_d524;

void func_0203d4d4(Obj_d524 *p)
{
    char *base = DwcAp_GetWorkBlock(0x10);
    if (p->f0 == 5) {
        if (p->f2 == 0) return;
        switch (p->f8) {
        case 0xd:  base[0xd14] = 1; break;
        case 0xf:  base[0xd14] = 2; break;
        case 0x11: base[0xd14] = 3; break;
        default:   base[0xd14] = 4; break;
        }
    } else if (p->f0 == 7) {
        func_0203d34c(p->f4);
    }
}
