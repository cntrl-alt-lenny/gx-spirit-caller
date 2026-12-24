/* Ov002_StartSlotSelection: arm a type-8 request, or short-circuit (17
 * band-callers). If the done-flag data_ov002_022cd664[arg0] is already 1, call
 * func_ov002_0228f90c; otherwise fill the selection members of
 * data_ov002_022cf08c with a type-8 request carrying arg0/arg1/arg2.
 */
#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern void func_ov002_0228f90c(int, int, int);

void Ov002_StartSlotSelection(int arg0, int arg1, int arg2) {
    if (data_ov002_022cd664[arg0] == 1) {
        func_ov002_0228f90c(arg0, arg1, arg2);
    } else {
        data_ov002_022cf08c.selectionKind = 8;
        data_ov002_022cf08c.selectionFilter = arg2;
        data_ov002_022cf08c.actionRunning = 0;
        data_ov002_022cf08c.selectionDone = 0;
        data_ov002_022cf08c.selectionPlayer = arg0;
        data_ov002_022cf08c.selectionCard = arg1;
    }
}
