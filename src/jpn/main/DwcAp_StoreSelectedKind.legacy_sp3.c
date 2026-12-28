/* DwcAp_StoreSelectedKind: stmfd-only prologue + helper + global struct byte write.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     bl DwcAp_NormaliseNetworkKind()
 *     ldr r1, [pool]; ldr r1, [r1, #0]  ; r1 = *pool (= struct ptr)
 *     strb r0, [r1, #0x17]               ; struct->f17 = (u8)helper_ret
 *     pop
 */
struct F0203c824 {
    char pad[0x17];
    unsigned char f17;
};
extern struct F0203c824 *gDwcApContext;
extern unsigned int DwcAp_NormaliseNetworkKind(unsigned int x);

void DwcAp_StoreSelectedKind(unsigned int arg0) {
    gDwcApContext->f17 = (unsigned char)DwcAp_NormaliseNetworkKind(arg0);
}
