/* Dwc_GetPlayerMask: guard on global pointer gDwcControl; then build a
 * stack out-param via Dwc_GetPlayerList and tail-call Dwc_MakePlayerMask with
 * (out, a5c_result). sp3 routing.
 *
 *     ldr r0,=gDwcControl; ldr r0,[r0]; cmp r0,#0
 *     moveq r0,#0; return            ; if(!*daec) return 0
 *     add r0,sp,#0 ; bl Dwc_GetPlayerList ; r = a5c(&out)
 *     mov r1,r0 ; ldr r0,[sp]         ; arg0=out, arg1=r
 *     bl Dwc_MakePlayerMask ; return       ; tail call */

extern void *gDwcControl;      /* tested for NULL only */
extern int Dwc_GetPlayerList(unsigned char **out);
extern int Dwc_MakePlayerMask(unsigned char *arr, int count);

int Dwc_GetPlayerMask(void) {
    unsigned char *out;
    if (gDwcControl == 0) return 0;
    {
        int r = Dwc_GetPlayerList(&out);
        return Dwc_MakePlayerMask(out, r);
    }
}
