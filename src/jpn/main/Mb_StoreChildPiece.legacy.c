extern unsigned char *gMbParentPieceBuffer;
extern struct { int stride,count; } gMbPieceSizes;
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int Mb_HasAllPieces(int id);
unsigned char *Mb_StoreChildPiece(unsigned char *a, int id) {
 unsigned char n;
 int i;
 int off;
 if (gMbParentPieceBuffer == 0) return 0;
 n = a[2];
 if (n > gMbPieceSizes.count) return 0;
 i = id - 1;
 off = i << 5;
 func_02094688(a + 3, gMbParentPieceBuffer + off + n*gMbPieceSizes.stride, gMbPieceSizes.stride);
 *(unsigned int *)(gMbParentPieceBuffer + 0x1e0 + i*4) |= 1 << n;
 if (Mb_HasAllPieces(id)) return gMbParentPieceBuffer + off;
 return 0;
}
