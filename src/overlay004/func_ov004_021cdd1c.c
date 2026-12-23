/* func_ov004_021cdd1c: chain — call func_ov004_021cb278, then call
 * func_ov004_021c9f94(data_ov004_02211490), return 1.
 *
 *     push  {r3, lr}
 *     bl    func_ov004_021cb278
 *     ldr   r0, .L_pool
 *     bl    func_ov004_021c9f94
 *     mov   r0, #1
 *     pop   {r3, pc}
 *  .L_pool: .word data_ov004_02211490
 */
#include "game/ov004_core.h"

extern int func_ov004_021cb278(void);
extern void func_ov004_021c9f94(void *p);


int func_ov004_021cdd1c(void) {
    func_ov004_021cb278();
    func_ov004_021c9f94(&data_ov004_0220b500.sprites);
    return 1;
}
