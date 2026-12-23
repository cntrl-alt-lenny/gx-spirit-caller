/* GX_ResetBankForSubBGExtPltt: C-41 sibling — mask 0x40000000, helper resetBankForX_,
 * data 021a631a.
 *
 * See `func_0208cc18.c` for recipe rationale.
 */

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern int resetBankForX_(void *arg);
extern char data_021a631a[];

int GX_ResetBankForSubBGExtPltt(void) {
    DISPCNT &= ~0x40000000;
    return resetBankForX_(data_021a631a);
}
