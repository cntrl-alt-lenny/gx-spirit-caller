#include <nitro/mi.h>

typedef struct Config {
    int mode;
    int pad[5];
    int (*alloc)(int);
    int f1c;
    int f20;
    int size;
    int buffer;
    void *value;
    int width;
    int height;
} Config;

typedef struct State {
    int mode;
    int (*alloc)(int);
    int f8;
    void (*callback)(void);
    int (*ready)(void);
    int f14;
    int f18;
    int buffer;
    int size;
    int width;
    int f28;
    int f2c;
} State;

extern Config *data_0219ecd8;
extern State data_0219ecec;
extern int data_0219ecdc, data_0219ece0, data_0219ece4, gOwnIpAddress;
extern short data_02101e64[];
extern int SOCL_LinkIsOn(void);
extern void SOCLi_DhcpTimeout(void);
extern void SOCLi_SetMyIP(void);
extern void SOCLi_TrashSocket(void);
extern void CPSi_RecvCallbackFunc(int a, int b, int c, int d);
extern void CPS_SetThreadPriority(void *value);
extern void CPS_SetScavengerCallback(void *p);
extern void CPS_Startup(State *p);
extern void WCM_SetRecvDCFCallback(int callback);

void SOCLi_StartupCPS(void) {
    State *s = &data_0219ecec;
    Config *cfg = data_0219ecd8;
    int width, height;
    void *value;

    MI_CpuFill8(s, 0, 0x30);
    s->alloc = cfg->alloc;
    s->f8 = cfg->f1c;
    s->ready = SOCL_LinkIsOn;
    s->f14 = 0;
    s->f18 = 0;
    s->f2c = data_0219ecdc;
    if (cfg->size) {
        s->size = cfg->size;
    } else {
        s->size = 0x4000;
    }
    if (cfg->buffer) {
        s->buffer = cfg->buffer;
    } else {
        s->buffer = data_0219ecd8->alloc(s->size);
    }
    width = cfg->width;
    height = cfg->height;
    if (!width) {
        width = 0x240;
    }
    if (!height) {
        height = 0x10c0;
    }
    s->width = width - 0x28;
    data_02101e64[1] = height;
    data_02101e64[2] = height / 2;
    gOwnIpAddress = 0;
    if (cfg->mode) {
        data_0219ece4 = 1;
        s->mode = 0;
        s->callback = SOCLi_DhcpTimeout;
        s->f28 = data_0219ece0;
    } else {
        data_0219ece4 = 0;
        s->mode = 1;
        s->callback = SOCLi_SetMyIP;
    }
    value = cfg->value;
    if (!value) {
        value = (void *)0xb;
    }
    CPS_SetThreadPriority(value);
    WCM_SetRecvDCFCallback((int)CPSi_RecvCallbackFunc);
    CPS_SetScavengerCallback(SOCLi_TrashSocket);
    CPS_Startup(s);
}
