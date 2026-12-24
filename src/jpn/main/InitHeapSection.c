/* InitHeapSection: makes an empty list; the two pointers stand first in each object. */
#include <nnsys/fnd.h>

void InitHeapSection(void *list) {
    NNS_FndInitList(list, 0);
}
