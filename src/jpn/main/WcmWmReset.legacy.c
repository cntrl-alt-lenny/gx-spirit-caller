#include <nitro/wcm.h>

typedef struct { char pad[0x226b]; unsigned char flag; } State;
extern State *data_021a07ac;
extern int WcmWcmbReset();
typedef struct Callback Callback;
extern int WM_Reset(void (*callback)(Callback *));
extern int WcmNotify(int a, int b, int c, int d);

int WcmWmReset(void) {
    int r = data_021a07ac->flag;
    if (r != 0)
        return r;
    data_021a07ac->flag = 1;
    r = WM_Reset((void (*)(Callback *))WcmWcmbReset);
    if (r == 2)
        return r;
    WcmSetPhase(0xb);
    return WcmNotify(7, 0, 0, 0x610);
}
