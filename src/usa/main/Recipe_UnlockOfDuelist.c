/* Recipe_UnlockOfDuelist: 2-prelim-call gate + conditional call.
 *
 *     push  {r4, lr}
 *     bl    Duelist_GetPerson
 *     bl    Recipe_GetNumberOfPerson
 *     subs  r4, r0, #0x1
 *     movmi r0, #0x0
 *     popmi {r4, pc}
 *     mov   r1, r4
 *     mov   r0, #0x1
 *     bl    Recipe_IsAvailable
 *     cmp   r0, #0x0
 *     movne r0, #0x0
 *     popne {r4, pc}
 *     mov   r0, #0x1
 *     mov   r1, r4
 *     mov   r2, r0
 *     bl    Recipe_SetAvailable
 *     mov   r0, #0x1
 *     pop   {r4, pc}
 */

extern int Duelist_GetPerson(int);
extern int Recipe_GetNumberOfPerson(int);
extern int Recipe_IsAvailable(int a, int b);
extern void Recipe_SetAvailable(int a, int b, int c);

int Recipe_UnlockOfDuelist(int arg0) {
    int r;
    r = Recipe_GetNumberOfPerson(Duelist_GetPerson(arg0)) - 1;
    if (r < 0) return 0;
    if (Recipe_IsAvailable(1, r) != 0) return 0;
    Recipe_SetAvailable(1, r, 1);
    return 1;
}
