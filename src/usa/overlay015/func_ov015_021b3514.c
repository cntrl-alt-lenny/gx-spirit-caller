/* func_ov015_021b3514: draw cell `idx` into the supplied surface — bail to 0 if
 * the table is dead, look up the cell record (entry[2]=glyph, entry[3]=advance),
 * and if no surface just return the advance; otherwise build the glyph onto a
 * scratch printer and blit it, returning the advance. (ov015) */
extern void FS_InitFile(void *);
extern void func_ov015_021b3428(void *, int);
extern void FS_OpenFile(void *, void *);
extern void FS_SeekFile(void *, int, int);
extern void DC_FlushRange(void *, int);
extern void func_02038a84(void *, void *, int);
extern void FS_CloseFile(void *);
extern char data_ov015_021b5d08[];
extern char data_ov015_021b5d24[];
int func_ov015_021b3514(int idx, void *surface) {
    char cfg[0x40];
    char glyph[0x48];
    char *tbl = data_ov015_021b5d24;
    char *entry;
    int gfx, adv;
    if (*(int *)(data_ov015_021b5d08 + 0xa94) == 0)
        return 0;
    entry = *(char **)(tbl + 0xa78) + idx * 16;
    gfx = *(int *)(entry + 0x8);
    adv = *(int *)(entry + 0xc);
    if (surface == 0)
        return adv;
    FS_InitFile(glyph);
    func_ov015_021b3428(cfg, 2);
    FS_OpenFile(glyph, cfg);
    FS_SeekFile(glyph, gfx, 0);
    DC_FlushRange(surface, 0x200);
    func_02038a84(glyph, surface, adv);
    FS_CloseFile(glyph);
    return adv;
}
