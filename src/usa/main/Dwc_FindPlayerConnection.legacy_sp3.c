/* Dwc_FindPlayerConnection: guard on global pointer gDwcControl; then scan the
 * 32-entry pointer table gDwcConnectionSlots, returning the first entry e
 * whose Gt2_GetConnectionData(e)[1] equals arg, else 0. sp3 routing.
 *
 *     ldr r1, =gDwcControl ; mov r6, r0
 *     ldr r0, [r1]; cmp r0,#0; moveq r0,#0; return   ; if(!*daec)ret0
 *     ldr r4, =gDwcConnectionSlots ; mov r5, #0
 *  .L_24: ldr r0,[r4,r5,lsl#2]; cmp r0,#0; beq .L_48
 *         bl Gt2_GetConnectionData; ldrb r0,[r0,#1]; cmp r6,r0
 *         ldreq r0,=gDwcConnectionSlots; ldreq r0,[r0,r5,lsl#2]; return
 *  .L_48: add r5,#1; cmp r5,#0x20; blt .L_24
 *         mov r0,#0 ; return
 *
 * Returns the matched table entry (a pointer) or 0. The guard reads
 * the gDwcControl global pointer (non-null check) before scanning. */

struct Gt2Connection;
extern void *Gt2_GetConnectionData(struct Gt2Connection *connection);
extern void *gDwcControl;      /* global pointer; only tested for NULL */
extern struct Gt2Connection *gDwcConnectionSlots[32];

struct Gt2Connection *Dwc_FindPlayerConnection(int key) {
    int i;
    if (gDwcControl == 0) return 0;
    for (i = 0; i < 0x20; i++) {
        struct Gt2Connection *e = gDwcConnectionSlots[i];
        if (e != 0) {
            if (key == (int)((unsigned char *)Gt2_GetConnectionData(e))[1]) return gDwcConnectionSlots[i];
        }
    }
    return 0;
}
