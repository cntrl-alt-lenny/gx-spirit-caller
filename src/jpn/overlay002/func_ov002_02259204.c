/* func_ov002_02259204: arm a type-7 request in the selection members of
 * data_ov002_022cf08c (21 band-callers). Sets the command id (7), stashes
 * arg0 as the request param, clears the two status words, copies the current
 * selection (data_ov002_022cd65c.f4), and clears the result word.
 */
#include "../game/ov002_duel.h"

struct g73c { char _a[4]; int f4; };

extern struct g73c data_ov002_022cd65c;

void func_ov002_02259204(int arg0) {
    data_ov002_022cf08c.selectionKind = 7;
    data_ov002_022cf08c.selectionFilter = arg0;
    data_ov002_022cf08c.actionRunning = 0;
    data_ov002_022cf08c.selectionDone = 0;
    data_ov002_022cf08c.selectionPlayer = data_ov002_022cd65c.f4;
    data_ov002_022cf08c.selectionCard = 0;
}
