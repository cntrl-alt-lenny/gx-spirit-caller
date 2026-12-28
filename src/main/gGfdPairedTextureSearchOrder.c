/* jump_table (2 pointers, 0x8 bytes) */
extern char gGfdFrmTexVramRegions;
extern char gGfdFrmTexVramRegion3;

void *gGfdPairedTextureSearchOrder[2] = {
    &gGfdFrmTexVramRegions,
    &gGfdFrmTexVramRegion3,
};
