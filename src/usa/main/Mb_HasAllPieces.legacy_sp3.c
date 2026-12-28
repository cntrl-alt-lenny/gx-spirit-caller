extern unsigned char *gMbParentPieceBuffer;
extern struct { int stride,count; } gMbPieceSizes;
int Mb_HasAllPieces(int id) {
 unsigned short i=0;
 while((int)i<gMbPieceSizes.count) {
  if(!( *(unsigned int *)(gMbParentPieceBuffer+(id-1)*4+0x1e0) & (1<<i))) return 0;
  i++;
 }
 return 1;
}
