#include "../game/wireless_scan.h"
#include "../game/library_objects.h"

typedef struct {
    unsigned char pad00[6];
    unsigned short size;
    unsigned char pad08[16];
    unsigned char destination[6];
    unsigned char source[6];
    unsigned char pad24[8];
    unsigned char data[1];
} DcfFrame;

extern WcmCpsifWork gWcmCpsifWork;

void WCMi_CpsifRecvCallback(char *payload) {
    DcfFrame *frame = (DcfFrame *)payload;
    void (*receive)(void *, void *, unsigned char *, unsigned int) = gWcmCpsifWork.recvCallback;

    if (receive == 0) {
        return;
    }
    receive(frame->source, frame->destination, frame->data, frame->size);
}
