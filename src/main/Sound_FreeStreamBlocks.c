/* Sound_FreeStreamBlocks: free four optional pointers at +0x78..+0x84.
 * For each: if(p->fN){ Sound_FreeArchiveBlock(p->fN,0); p->fN=0; }
 * The last one uses the conditional-return (ldmeqia) epilogue.
 */
struct SoundArcBlock;
extern void Sound_FreeArchiveBlock(struct SoundArcBlock *block, int unregister);

typedef struct {
    char   _pad00[0x78];
    void  *f78;   /* +0x78 */
    void  *f7c;   /* +0x7c */
    void  *f80;   /* +0x80 */
    void  *f84;   /* +0x84 */
} Obj;

void Sound_FreeStreamBlocks(Obj *p) {
    if (p->f78) { Sound_FreeArchiveBlock(p->f78, 0); p->f78 = 0; }
    if (p->f7c) { Sound_FreeArchiveBlock(p->f7c, 0); p->f7c = 0; }
    if (p->f80) { Sound_FreeArchiveBlock(p->f80, 0); p->f80 = 0; }
    if (p->f84) { Sound_FreeArchiveBlock(p->f84, 0); p->f84 = 0; }
}
