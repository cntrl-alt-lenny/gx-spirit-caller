/* WcmSearchApList: find the list node whose 6-byte address equals addr, in the
 * list headed at gWcmWork + 0x2270 (only once the table is populated). */
#include <nitro/wcm.h>

#include "../game/library_objects.h"

typedef struct {
    unsigned char _pad_00[4];
    WcmApEntry *first;
} Head;

typedef struct {
    unsigned char _pad_00[0x2270];
    Head *head;
    unsigned int count;
} Block;

extern int WCM_CompareBssID(const unsigned char *a, const unsigned char *b);

WcmApEntry *WcmSearchApList(unsigned char *addr) {
    Block *b = WCMi_GetSystemWork();
    WcmApEntry *n = 0;
    Head *h = b->head;

    if (addr == 0) {
        return 0;
    }
    if (h != 0 && b->count > 0xc) {
        for (n = h->first; n != 0; n = n->next) {
            if (WCM_CompareBssID((unsigned char *)&n->bssDesc + 4, addr) != 0) {
                break;
            }
        }
    }
    return n;
}
