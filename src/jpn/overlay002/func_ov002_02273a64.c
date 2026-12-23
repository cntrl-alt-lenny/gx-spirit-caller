/* func_ov002_02273a64: Takes no args -> the global loads into r0 and is reused (orig). A stray live
 * arg would push the global to r1 (the 69% miss).
 */
#include "../game/ov002_selection.h"

extern int func_ov002_021df690(int a, int b);
extern int func_ov002_022719c4(void);
int func_ov002_02273a64(void) {
    if (data_ov002_022cd220.flag1) {
        func_ov002_021df690(data_ov002_022cd220.player, 500);
        return 1;
    }
    return func_ov002_022719c4();
}
