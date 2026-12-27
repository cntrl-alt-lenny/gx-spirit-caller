#include <nitro/wcm.h>

struct S0203eefc_A0 {
    unsigned char pad[0xd0d];
    unsigned char f_d0d;
    unsigned char pad_d0e[5];
    unsigned char f_d13;
};
extern unsigned int DwcAp_GetState(void);
extern void *DwcAp_GetWorkBlock(int sel);
extern int func_0203efe0(void *a0);
extern int func_0203ef50(char *self);
extern int func_0203ef18(void);
extern int func_0203eeac(struct S0203eefc_A0 *a0);
extern int func_0203ee90(unsigned char *p);
extern int func_0203ee44(void);
extern void DwcNetCheck_StopWorker(void);
extern void DwcNetCheck_FreeResources(void);

unsigned int func_0203f044(void) {
    unsigned int state = DwcAp_GetState();
    void *obj = DwcAp_GetWorkBlock(0x10);
    if (WCM_GetPhase() == 9) {
        switch (state) {
        case 10: state = func_0203efe0(obj); break;
        case 12: state = func_0203ef50(obj); break;
        case 13: state = func_0203ef18(); break;
        case 14: state = func_0203eeac(obj); break;
        case 15: state = func_0203ee90(obj); break;
        case 11: state = func_0203ee44(); break;
        }
    } else {
        switch (state) {
        case 15: state = func_0203ee90(obj); break;
        case 11: state = func_0203ee44(); break;
        case 14:
            DwcNetCheck_StopWorker();
            DwcNetCheck_FreeResources();
        default:
            *((unsigned char *)obj + (((struct S0203eefc_A0 *)obj)->f_d13 << 2) + 0x444) = 2;
            state = 11;
            break;
        }
    }
    return state;
}
