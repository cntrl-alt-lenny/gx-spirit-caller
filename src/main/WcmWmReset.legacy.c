#include <nitro/wcm.h>

typedef struct {
    char pad[0x226b];
    unsigned char flag;
} State;

extern State *gWcmWork;
extern void WcmWcmbReset(void *self);

typedef struct Callback Callback;
extern int WM_Reset(void (*callback)(Callback *));
extern void WcmNotify(int a, int b, int c, int d);

void WcmWmReset(void) {
    int r = gWcmWork->flag;

    if (r != 0) {
        return;
    }
    gWcmWork->flag = 1;
    r = WM_Reset((void (*)(Callback *)) WcmWcmbReset);
    if (r == 2) {
        return;
    }
    WcmSetPhase(0xb);
    WcmNotify(7, 0, 0, 0x610);
}
