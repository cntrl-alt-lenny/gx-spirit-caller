struct CharCanvas;
extern void InitCharCanvas(struct CharCanvas *dst, void *a, int b, int c, int p0,
        void (*draw)(void *, void *, int, int, int, void *),
        void (*clear)(void *, unsigned int),
        void (*clearArea)(void *, unsigned int, int, int, int, int), int p10);
extern void DrawGlyphLine(void *img, void *out, int x, int y, int n, void *src);
extern void ClearContinuous(void *img, unsigned int v);
extern void ClearAreaLine(void *s, unsigned int color, int x, int y, int w, int h);

void NNS_G2dCharCanvasInitForBG(void *a, void *b, int c, int d, int e) {
    InitCharCanvas(a, b, c, d, e,
                  DrawGlyphLine,
                  ClearContinuous,
                  ClearAreaLine,
                  c);
}
