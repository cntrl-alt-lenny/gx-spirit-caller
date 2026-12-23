/* WcmGetLinkLevel: threshold ladder (class B) returning 0/1/2/3 by unsigned
 * thresholds of WCMi_GetRssiAverage(). cmp/movcs/bcs cascade == if/else-if with
 * UNSIGNED compares (>=). Style A epilogue with sub-sp, push {lr} ->
 * `.legacy.c` (mwcc 1.2/sp2p3). Default 0 then conditional moves. */

extern unsigned int WCMi_GetRssiAverage(void);

int WcmGetLinkLevel(void) {
    unsigned int v = WCMi_GetRssiAverage();
    int r = 0;
    if (v >= 0x1c) {
        r = 3;
    } else if (v >= 0x16) {
        r = 2;
    } else if (v >= 0x10) {
        r = 1;
    }
    return r;
}
