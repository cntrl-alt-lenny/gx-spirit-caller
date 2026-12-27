#include <nitro/os_time.h>

typedef struct {
    void **object;
    unsigned int state;
    char pad[0x28];
    int active;
    unsigned long long tick;
} State;
extern State *gDwcLogin;
extern int Dwc_HasError(void);
extern void DwcLogin_PollAuthentication(void);
extern void DwcLogin_FailLogin(int, int);
extern int func_02055f78(void **a0);
extern unsigned long long _ll_udiv(unsigned long long, unsigned int, int);

void DwcLogin_UpdateLogin(void) {
    unsigned long long diff;
    if (gDwcLogin == 0) return;
    if (Dwc_HasError() != 0) return;
    switch (gDwcLogin->state) {
    case 1:
        DwcLogin_PollAuthentication();
        break;
    case 2:
    case 3:
    case 4:
        if (gDwcLogin->object != 0 && *gDwcLogin->object != 0)
            func_02055f78(gDwcLogin->object);
        if (gDwcLogin->active != 0) {
            diff = (OS_GetTick() - gDwcLogin->tick) << 6;
            if (_ll_udiv(diff, 0x82ea, 0) > 0xea60) {
                DwcLogin_FailLogin(6, -0xee8e);
                gDwcLogin->active = 0;
            }
        }
        break;
    case 0:
    case 5:
        break;
    }
}
