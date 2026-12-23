/* func_0201d460: jump-table dispatch (cmp #8) -> tail-call helpers, returning
 * each helper's result; cases 4 and default return 0. The selector value is
 * left in r0 into each call (helpers declared (void) so r0 is not reloaded). */

#include <nitro/g2.h>

int func_0201d460(int sel) {
    switch (sel) {
    case 0: return G2_GetBG0ScrPtr();
    case 1: return G2_GetBG1ScrPtr();
    case 2: return G2_GetBG2ScrPtr();
    case 3: return G2_GetBG3ScrPtr();
    case 4: break;
    case 5: return G2S_GetBG0ScrPtr();
    case 6: return G2S_GetBG1ScrPtr();
    case 7: return G2S_GetBG2ScrPtr();
    case 8: return G2S_GetBG3ScrPtr();
    }
    return 0;
}
