/* default_link_is_on: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

int default_link_is_on(void) { return 1; }
