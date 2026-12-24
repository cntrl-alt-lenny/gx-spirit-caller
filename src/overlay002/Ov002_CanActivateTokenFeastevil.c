/* Ov002_CanActivateTokenFeastevil: sibling of Ov002_CanActivateMispolymerization — queries
 * Card_IsToken. */
#include "ov002_core.h"
extern char data_ov002_022d0250[];
extern int Card_IsToken(int id);
struct SlotU16 { u16 id : 13; };
int Ov002_CanActivateTokenFeastevil(void *arg0) {
    int idx;
    if (((unsigned)(*(u16 *)((char *)arg0 + 2) << 20) >> 26) != 8) return 0;
    idx = (unsigned)(*(int *)((char *)arg0 + 20) << 23) >> 21;
    return Card_IsToken(((struct SlotU16 *)(data_ov002_022d0250 + idx))->id);
}
