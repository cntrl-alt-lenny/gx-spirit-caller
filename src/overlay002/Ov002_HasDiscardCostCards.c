/* Ov002_HasDiscardCostCards: map (arg3, arg4) to a kind code (arg4 -> 7, else arg3 ->
 * 1/0) and forward to Ov002_HasHandCostByCategory. */
#include "ov002_core.h"
extern int Ov002_HasHandCostByCategory(int player, int remaining, int excluded, int kind);
int Ov002_HasDiscardCostCards(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int v = 0;
    if (arg3) v = 1;
    if (arg4) v = 7;
    return Ov002_HasHandCostByCategory(arg0, arg1, arg2, v);
}
