/* DwcAp_MakeSubnetMask — build mask (~0u << (32-n)) by a shift loop, then byteswap it.
 * Class D: loop-built shift + 4-byte reverse (and/orr assembly).
 * Leaf, no struct. arg r0 = n (1..32). */
#include "../game/dwc_ap.h"

unsigned DwcAp_MakeSubnetMask(int n) {
    int k = 0x20 - n;
    unsigned mask = ~0u;
    int i = 0;
    if (k > 0) {
        do { i++; mask <<= 1; } while (i < k);
    }
    /* byteswap mask: rev32 via shift+mask+orr in this exact lane order */
    return ((mask >> 24) & 0xff)
         | ((mask >> 8)  & 0xff00)
         | ((mask << 8)  & 0xff0000)
         | ((mask << 24) & 0xff000000u);
}
