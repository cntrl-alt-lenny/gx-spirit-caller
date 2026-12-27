/* When the pending flag is clear, run Ov002_StartMarkOncePerTurn before choosing graveyard cards.
 */
#include "ov002_core.h"
extern int Ov002_StartMarkOncePerTurn(void *effect, int);
extern int Ov002_StartRemoveChosenGraveCards(void *effect, int b);
int Ov002_StartMarkUseAndRemoveFromGrave(void *arg0, int arg1) {
    if (*(int *)(data_ov002_022ce288 + 1460) == 0)
        Ov002_StartMarkOncePerTurn(arg0, arg1);
    return Ov002_StartRemoveChosenGraveCards(arg0, arg1);
}
