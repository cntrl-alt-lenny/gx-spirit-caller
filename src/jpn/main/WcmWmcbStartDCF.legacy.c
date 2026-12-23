#include <nitro/os_cache.h>
#include <nitro/wcm.h>

typedef struct {
    unsigned short pad0;
    unsigned short state;
    unsigned short kind;
    unsigned short pad6;
    char *payload;
} Event;
extern void *data_021a07ac;
extern int WcmNotify(int a, int b, int c, int d);
extern void WCMi_CpsifRecvCallback(char *a0);
extern void WCMi_ShelterRssi(int a0);

void WcmWmcbStartDCF(Event *self) {
    switch (self->state) {
    case 0:
        switch (self->kind) {
        case 0xe:
            if (*(int *)((char *)data_021a07ac + 0x2260) == 0xc) {
                WcmSetPhase(8);
                WcmWmReset();
            } else {
                WcmSetPhase(9);
                WcmNotify(0, (int)((char *)data_021a07ac + 0x2140), 0, 0x872);
            }
            return;
        case 0xf:
            WCMi_ShelterRssi((*(unsigned short *)(self->payload + 0xe) >> 8) & 0xff);
            DC_InvalidateRange(self->payload, 0x620);
            WCMi_CpsifRecvCallback(self->payload);
            return;
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, (int)((char *)data_021a07ac + 0x2140), self->kind, 0x881);
            return;
        }
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, (int)((char *)data_021a07ac + 0x2140), 0, 0x88c);
        return;
    }
}
