/* WcmSearchIndexedApList: find the list node whose key (offset 4) equals key, in the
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

WcmApEntry *WcmSearchIndexedApList(int key) {
    Block *b = WCMi_GetSystemWork();
    WcmApEntry *n = 0;

    if (b->head != 0 && b->count > 0xc) {
        for (n = b->head->first; n != 0; n = n->next) {
            if (n->index == key) {
                break;
            }
        }
    }
    return n;
}
