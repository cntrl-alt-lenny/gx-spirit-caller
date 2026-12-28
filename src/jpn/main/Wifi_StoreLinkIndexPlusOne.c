/* Wifi_StoreLinkIndexPlusOne: call helper, if non-null result write byte. Returns
 * void; uses predicated body.
 *
 *     stmdb sp!, {r3, r4, r5, lr}
 *     mov   r5, r0
 *     mov   r4, r1
 *     bl    Wifi_GetLinkTask
 *     cmp   r0, #0x0
 *     addne r1, r4, #0x1
 *     addne r0, r0, r5
 *     strneb r1, [r0, #0x448]
 *     ldmia sp!, {r3, r4, r5, pc}
 */

extern void *Wifi_GetLinkTask(void);

void Wifi_StoreLinkIndexPlusOne(int p, int idx) {
    unsigned char *r = Wifi_GetLinkTask();
    if (r != 0) {
        unsigned char *t = r + p + 0x448;
        *t = (unsigned char)(idx + 1);
    }
}
