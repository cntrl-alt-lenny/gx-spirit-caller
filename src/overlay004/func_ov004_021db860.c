/* func_ov004_021db860: thunk — tail-call func_ov004_021c9f94(&data).
 *
 *     ldr ip, .L_021db86c    ; func_ov004_021c9f94
 *     ldr r0, .L_021db870    ; data_ov004_02211490
 *     bx  ip
 */
#include "game/ov004_core.h"

extern int func_ov004_021c9f94(void *p);


int func_ov004_021db860(void) {
    return func_ov004_021c9f94(&data_ov004_0220b500.sprites);
}
