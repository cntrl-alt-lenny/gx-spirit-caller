/* Wh_OnParentPacketsEnded: tag-based dispatch + helper (sp1p5 default — natural form).
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #0x2]
 *     cmp   r0, #0x0
 *     beq   .L_0201f770
 *     bl    Wh_SetError
 *     bl    Wh_Reset
 *     pop   {r3, pc}
 * .L_0201f770:
 *     bl    WH_StateInEndParent
 *     cmp   r0, #0x0
 *     popne {r3, pc}
 *     ldr   r0, .L_0201f79c
 *     ldr   r1, [r0, #0x38]
 *     cmp   r1, #0x0
 *     beq   .L_0201f794
 *     ldr   r0, .L_0201f7a0
 *     blx   r1
 * .L_0201f794:
 *     bl    Wh_Reset
 *     pop   {r3, pc}
 * .L_0201f79c: .word gWhConnectToFirst
 * .L_0201f7a0: .word data_020c64b8
 */

typedef void (*fn_0201f754_t)(void *p);

typedef struct {
    char            _pad[0x38];
    fn_0201f754_t   fn;          /* +0x38 */
} container_0201f754_t;

typedef struct {
    char              _pad0[0x2];
    unsigned short    tag;       /* +0x2 */
} arg_0201f754_t;

extern container_0201f754_t gWhConnectToFirst;
extern void *data_020c64b8;
extern void Wh_SetError(unsigned int tag);
extern int  WH_StateInEndParent(void);
extern void Wh_Reset(void);

void Wh_OnParentPacketsEnded(arg_0201f754_t *arg) {
    if (arg->tag != 0) {
        Wh_SetError(arg->tag);
        Wh_Reset();
        return;
    }
    if (WH_StateInEndParent() != 0) return;
    if (gWhConnectToFirst.fn != 0) {
        gWhConnectToFirst.fn(&data_020c64b8);
    }
    Wh_Reset();
}
