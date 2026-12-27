#include <nitro/os_time.h>

typedef struct {
    char                  pad_cb0[0xcb0];
    long long             field_cb0;  /* +0xcb0..0xcb7 */
    char                  pad_d11[0xd11 - 0xcb8];
    volatile signed char  field_d11;  /* +0xd11 */
} Obj0203e8b8;

extern long long _ll_udiv(int lo, int hi, unsigned int c, int d);
extern int        func_0203e4f0(void *p, int state);
extern void       DwcAp_StartSearch(int a0, int a1, int a2, int a3);
extern char       data_020bed88[];
extern char       data_020bed90[];

int func_0203e868(Obj0203e8b8 *obj) {
    long long diff = (OS_GetTick() - obj->field_cb0) << 6;
    if ((unsigned long long)_ll_udiv((int)diff, (int)(diff >> 32), 0x82ea, 0) < 0x12c) {
        goto ret3;
    }
    obj->field_d11 = obj->field_d11 + 2;
    if (obj->field_d11 >= 0xd) {
        return func_0203e4f0(obj, 3);
    }
    obj->field_cb0 = OS_GetTick();
    DwcAp_StartSearch((int)data_020bed88, (int)data_020bed90, obj->field_d11, 0x200000);
ret3:
    return 3;
}
