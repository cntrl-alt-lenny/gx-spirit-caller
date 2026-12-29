/* Dgt_ProcessHash2Blocks runs in ARM mode, so its address needs no Thumb bit. */

extern char Dgt_ProcessHash2Blocks;

void *gDgtHash2BlockFunc = &Dgt_ProcessHash2Blocks;
