/* Ov020_ClearQuestion: clear the 0xaa0-offset region of the work buffer,
 * sized by the current page count * 0x360.
 *
 *     bl    Vram_GetBankBaseCD
 *     ldr   r2, =gOv020_Allocator
 *     mov   r1, #0x360
 *     ldr   r3, [r2, #0x8d8]
 *     mul   r2, r3, r1
 *     add   r1, r0, #0xaa0
 *     mov   r0, #0x0
 *     bl    func_02094398
 */

extern void *Vram_GetBankBaseCD(void);
extern char gOv020_Allocator[];
extern void func_02094398(int val, void *dest, unsigned int size);

void Ov020_ClearQuestion(void) {
    char *buf = (char *)Vram_GetBankBaseCD();
    func_02094398(0, buf + 0xaa0, *(int *)(gOv020_Allocator + 0x8d8) * 0x360);
}
