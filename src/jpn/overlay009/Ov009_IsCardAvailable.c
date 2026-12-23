#include "../game/ov009_core.h"

extern u32 func_0202b678(int card);         /* a number from the data of the card, up to 31 */
extern int func_0202bacc(int card);         /* a flag of the card in the saved game */
extern char data_02105e6c[];                /* a part of the saved game */

/* Can the card be bought? Yes if its flag is set, or the bit for its number in the saved game. */
int Ov009_IsCardAvailable(Keypad *keypad, int card) {
    int number = func_0202b678(card);

    if (func_0202bacc(card) != 0) {
        return 1;
    }
    return ((1 << (number - 1)) & *(int *)(data_02105e6c + 0x864)) != 0;
}
