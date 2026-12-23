/* GX_ResetBankForSubOBJExtPltt: C-41 sibling — mask 0x80000000, helper resetBankForX_,
 * data 021a631c.
 *
 * See `func_0208cc18.c` for recipe rationale.
 */

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern int resetBankForX_(void *arg);
extern char data_021a631c[];

int GX_ResetBankForSubOBJExtPltt(void) {
    DISPCNT &= ~0x80000000;
    return resetBankForX_(data_021a631c);
}
