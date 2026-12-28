/* WM_StartMP: starts exchanging packets with the other consoles. `frequency`: exchanges in a frame
 * (guess). */
#include "../game/wireless_library.h"
#include <nitro/mi.h>

int WM_StartMP(WmCallback callback, void *receiveBuffer, int receiveSize, void *sendBuffer,
    unsigned short sendSize, unsigned short frequency) {
    WmMpOptions options;

    Fill32(0, &options, sizeof(options));
    options.flags = WM_MP_FREQUENCY | WM_MP_UNK06;
    options.frequency = frequency;
    options.unk06 = frequency;
    return WMi_StartMP(callback, receiveBuffer, receiveSize, sendBuffer, sendSize, &options);
}
