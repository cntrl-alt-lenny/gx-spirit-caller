#include "../game/wcm_state.h"
#include "../game/wireless_scan.h"
#include "../game/library_objects.h"

/* Search channels 1 to 13 after the previous channel. With no bit set, wrap to the
 * first channel tried. */
unsigned short WcmGetNextScanChannel(int previous) {
    int skipped;
    int candidate;
    int mask;

    candidate = previous;
    skipped = 0;
    mask = gWcmWork->option;

    do {
        if ((mask & (1 << (candidate % 13 + 1))) != 0) {
            break;
        }
        skipped++;
        candidate++;
    } while (skipped < 13);
    return (previous + skipped) % 13 + 1;
}
