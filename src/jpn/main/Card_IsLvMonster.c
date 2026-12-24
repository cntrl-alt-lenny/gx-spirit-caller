/* Card_IsLvMonster: returns `Card_GetLvFamily() > 0`.
 *
 *     bl Card_GetLvFamily
 *     cmp r0, #0
 *     movgt r0, #1
 *     movle r0, #0
 */

extern int Card_GetLvFamily(int);
int Card_IsLvMonster(int arg0) {
    return Card_GetLvFamily(arg0) > 0;
}
