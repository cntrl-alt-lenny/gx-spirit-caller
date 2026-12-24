/* func_02051a84: P-9 early-return — call-twice, byte-field read (sp3 prologue).
 *
 *     push  {lr}
 *     sub   sp, sp, #0x4
 *     bl    DwcMatch_GetWork
 *     cmp   r0, #0x0
 *     addeq sp, sp, #0x4
 *     mvneq r0, #0x0
 *     popeq {pc}
 *     bl    DwcMatch_GetWork
 *     ldrb  r0, [r0, #0x15]
 *     add   sp, sp, #0x4
 *     pop   {pc}
 */

typedef struct {
    char            _pad[0x15];
    unsigned char   f15;
} obj_02051a84_t;

extern obj_02051a84_t *DwcMatch_GetWork(void);

int func_02051a84(void) {
    if (DwcMatch_GetWork() == 0) return -1;
    return DwcMatch_GetWork()->f15;
}
