/* Duelist_GetState: GetSystemWork + Duelist_GetPerson + table offset.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     bl    GetSystemWork
 *     mov   r4, r0                ; r4 = system work base
 *     mov   r0, r5
 *     bl    Duelist_GetPerson         ; returns 1-based index
 *     sub   r1, r0, #0x1
 *     mov   r0, #0x18
 *     mla   r0, r1, r0, r4        ; r0 = base + (idx-1) * 0x18
 *     pop   {r3, r4, r5, pc}
 */

extern void *GetSystemWork(void);
extern int Duelist_GetPerson(int x);

void *Duelist_GetState(int x) {
    char *base = (char *)GetSystemWork();
    int idx = Duelist_GetPerson(x);
    return base + (idx - 1) * 0x18;
}
