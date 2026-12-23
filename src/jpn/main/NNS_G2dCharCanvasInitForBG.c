/* NNS_G2dCharCanvasInitForBG: forwarder. Passes r0-r3 through, plus 5th incoming
 * stack arg, three function addresses, and arg3 again, to InitCharCanvas. */

extern void InitCharCanvas(void *a, void *b, int c, int d, int e,
                          void *f, void *g, void *h, int i);
extern void DrawGlyphLine(void);
extern void ClearContinuous(void);
extern void ClearAreaLine(void);

void NNS_G2dCharCanvasInitForBG(void *a, void *b, int c, int d, int e) {
    InitCharCanvas(a, b, c, d, e,
                  (void *)DrawGlyphLine,
                  (void *)ClearContinuous,
                  (void *)ClearAreaLine,
                  c);
}
