/* push {r4, lr}; mov r4, r0
 *   mov r0, #2; mov r1, #3; bl CardText_Init
 *   mov r0, #0; str r0, [r4]; pop
 */

extern void CardText_Init(int a, int b);

void func_ov002_022b51b4(int *p) {
    CardText_Init(2, 3);
    *p = 0;
}
