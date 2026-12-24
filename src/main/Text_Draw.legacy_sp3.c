/* Text_Draw: family 6 — 6-arg wrapper + fn-ptr stack arg.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #0xc
 *     ldr ip, [sp, #0x10]   ; arg4 (stack incoming)
 *     ldr lr, [sp, #0x14]   ; arg5 (stack incoming)
 *     str ip, [sp, #0]; ldr ip, [pool]; str lr, [sp, #4]; str ip, [sp, #8]
 *     bl Text_Layout(a, b, c, d, e, f, &Text_DrawGlyph)
 *     add sp, sp, #0xc; ldmfd sp!, {pc}
 *
 * Sibling family: 3 main picks with same 6-arg wrapper shape.
 */
typedef void (*DrawGlyph)(int *, int, int, int, int, int);
extern void Text_DrawGlyph(int *, int, int, int, int, int);
extern void Text_Layout(void *, int, int, int, int, int, DrawGlyph);

void Text_Draw(void *a, char *b, int c, int d, int e, int f) {
    Text_Layout(a, (int)b, c, d, e, f, Text_DrawGlyph);
}
