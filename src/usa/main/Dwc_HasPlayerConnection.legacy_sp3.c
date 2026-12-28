/* Dwc_HasPlayerConnection: scan the 32-entry pointer table gDwcConnectionSlots; for
 * each non-null entry e, compare arg against Gt2_GetConnectionData(e)[1];
 * return 1 on first match, 0 if none. sp3 routing.
 *
 *     mov r6, r0 ; mov r5, #0 ; ldr r4, =gDwcConnectionSlots
 *  .L_10: ldr r0,[r4,r5,lsl#2]; cmp r0,#0; beq .L_30
 *         bl Gt2_GetConnectionData; ldrb r0,[r0,#1]; cmp r6,r0
 *         moveq r0,#1; return
 *  .L_30: add r5,#1; cmp r5,#0x20; blt .L_10
 *         mov r0,#0; return */

struct Gt2Connection;
extern void *Gt2_GetConnectionData(struct Gt2Connection *connection);
extern struct Gt2Connection *gDwcConnectionSlots[32];

int Dwc_HasPlayerConnection(int key) {
    int i;
    for (i = 0; i < 0x20; i++) {
        struct Gt2Connection *e = gDwcConnectionSlots[i];
        if (e != 0) {
            if (key == (int)((unsigned char *)Gt2_GetConnectionData(e))[1]) return 1;
        }
    }
    return 0;
}
