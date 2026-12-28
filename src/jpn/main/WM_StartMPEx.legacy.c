/* WM_StartMPEx: WM_StartMP with more options, of which only the place is known. */
#include "../game/wireless_library.h"
#include <nitro/mi.h>

int WM_StartMPEx(WmCallback callback, void *receiveBuffer, int receiveSize, void *sendBuffer,
    unsigned short sendSize, unsigned short frequency, unsigned short unk16, int unk18, int unk19,
    int setsUnk08, int unk1a) {
    WmMpOptions options;

    Fill32(0, &options, sizeof(options));
    options.flags = 0x1e00 | WM_MP_FREQUENCY | WM_MP_UNK06;
    options.frequency = frequency;
    options.unk06 = frequency;
    options.unk16 = unk16;
    options.unk18 = unk18;
    options.unk19 = unk19;
    options.unk1a = unk1a;
    if (setsUnk08) {
        options.flags |= WM_MP_UNK08;
        options.unk08 = frequency;
    }
    return WMi_StartMP(callback, receiveBuffer, receiveSize, sendBuffer, sendSize, &options);
}
