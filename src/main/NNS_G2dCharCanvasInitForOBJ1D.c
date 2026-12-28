/* NNS_G2dCharCanvasInitForOBJ1D: looks up two bytes in gObjMaxSizeShifts, by the logarithms of height and width (3 at
 * most), and calls InitCharCanvas with them in one word.
 *
 * Kept as assembly: it uses the clz instruction, which the compiler does not make from plain C. */

struct CharCanvas;
extern void InitCharCanvas(struct CharCanvas *dst, void *a, int b, int c, int p0,
        void (*draw)(void *, void *, int, int, int, void *),
        void (*clear)(void *, unsigned int),
        void (*clearArea)(void *, unsigned int, int, int, int, int), int p10);
extern unsigned char gObjMaxSizeShifts[4][4][2];
extern void DrawGlyph1D(void *img, void *out, int x, int y, int n, void *src);
extern void ClearContinuous(void *img, unsigned int v);
extern void ClearArea1D(void *s, unsigned int color, int x, int y, int w, int h);

asm void NNS_G2dCharCanvasInitForOBJ1D(void *canvas, int chars, int width, int height, int bpp) {
    nofralloc
    stmdb sp!, {r4, r5, r6, lr}
    sub sp, sp, #0x18
    cmp r2, #0x8
    movlt r4, r2
    movge ip, #0x3
    clzlt r4, r4
    rsblt ip, r4, #0x1f
    cmp r3, #0x8
    movlt r4, r3
    movge r6, #0x3
    clzlt r4, r4
    rsblt r6, r4, #0x1f
    ldr r4, =gObjMaxSizeShifts
    ldr r5, [sp, #0x28]
    add r4, r4, r6, lsl #0x3
    ldrb r6, [r4, ip, lsl #0x1]
    add ip, r4, ip, lsl #0x1
    ldr r4, =DrawGlyph1D
    strb r6, [sp, #0x14]
    ldrb r6, [ip, #0x1]
    ldr lr, =ClearContinuous
    ldr ip, =ClearArea1D
    strb r6, [sp, #0x15]
    str r5, [sp]
    str r4, [sp, #0x4]
    str lr, [sp, #0x8]
    str ip, [sp, #0xc]
    ldr ip, [sp, #0x14]
    str ip, [sp, #0x10]
    bl InitCharCanvas
    add sp, sp, #0x18
    ldmia sp!, {r4, r5, r6, pc}
}
