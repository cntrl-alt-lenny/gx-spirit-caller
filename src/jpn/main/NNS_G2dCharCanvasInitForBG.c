extern void InitCharCanvas(void *dst, void *b, int c, int d, int e,
                          void *f, void *g, void *pc, int i);
extern void DrawGlyphLine(void *img, void *out, int x, int y, int n, void *src);
extern void ClearContinuous(void *img, unsigned int v);
extern void ClearAreaLine(void *s, unsigned int color, int x, int y, int w, int h);

void NNS_G2dCharCanvasInitForBG(void *a, void *b, int c, int d, int e) {
    InitCharCanvas(a, b, c, d, e,
                  (void *)DrawGlyphLine,
                  (void *)ClearContinuous,
                  (void *)ClearAreaLine,
                  c);
}
