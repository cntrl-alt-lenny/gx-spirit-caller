/* WH_StateOutSetChildWEPKey: tag-based dispatch + arg9 helper (sp1p5 default — natural form).
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #0x2]
 *     cmp   r0, #0x0
 *     beq   .L_0201fcec
 *     bl    Wh_SetError
 *     mov   r0, #0x9
 *     bl    Wh_SetState
 *     pop   {r3, pc}
 * .L_0201fcec:
 *     bl    WH_StateInStartChild
 *     cmp   r0, #0x0
 *     popne {r3, pc}
 *     ldr   r0, .L_0201fd1c
 *     ldr   r1, [r0, #0x38]
 *     cmp   r1, #0x0
 *     beq   .L_0201fd10
 *     ldr   r0, .L_0201fd20
 *     blx   r1
 * .L_0201fd10:
 *     mov   r0, #0x9
 *     bl    Wh_SetState
 *     pop   {r3, pc}
 * .L_0201fd1c: .word gWhConnectToFirst
 * .L_0201fd20: .word data_020c65b8
 */

typedef void (*fn_0201fccc_t)(void *p);

typedef struct {
    char            _pad[0x38];
    fn_0201fccc_t   fn;          /* +0x38 */
} container_0201fccc_t;

typedef struct {
    char              _pad0[0x2];
    unsigned short    tag;       /* +0x2 */
} arg_0201fccc_t;

extern container_0201fccc_t gWhConnectToFirst;
extern void *data_020c65b8;
extern void Wh_SetError(unsigned int tag);
extern int  WH_StateInStartChild(void);
extern void Wh_SetState(int x);

void WH_StateOutSetChildWEPKey(arg_0201fccc_t *arg) {
    if (arg->tag != 0) {
        Wh_SetError(arg->tag);
        Wh_SetState(9);
        return;
    }
    if (WH_StateInStartChild() != 0) return;
    if (gWhConnectToFirst.fn != 0) {
        gWhConnectToFirst.fn(&data_020c65b8);
    }
    Wh_SetState(9);
}
