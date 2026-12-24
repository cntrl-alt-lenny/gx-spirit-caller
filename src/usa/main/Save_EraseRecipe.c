/* Save_EraseRecipe: 2-call helper preserving arg.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r1, #0x0
 *     mov   r5, r0
 *     bl    Save_WriteRecipe
 *     mov   r4, r0
 *     mov   r0, #0x0
 *     mov   r1, r5
 *     mov   r2, r0
 *     bl    Recipe_SetAvailable
 *     mov   r0, r4
 *     pop   {r3, r4, r5, pc}
 */

extern int Save_WriteRecipe(int a, int b);
extern void Recipe_SetAvailable(int a, int b, int c);

int Save_EraseRecipe(int x) {
    int r = Save_WriteRecipe(x, 0);
    Recipe_SetAvailable(0, x, 0);
    return r;
}
