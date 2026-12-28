/* Mb_HasTaskWorker: returns 1 iff `*gMbTaskWorker` is non-zero.
 * Same shape as Dwc_HasError on a different data global.
 */

extern int gMbTaskWorker;

int Mb_HasTaskWorker(void) {
    return gMbTaskWorker != 0;
}
