/* Release the model buffers and each attached list. */
extern void Task_InvokeLocked(void *block);
extern int Object3d_FreeModelArrays(void *model);
extern int Object3d_FreeNodeAnimation(void *block);
extern int Object3d_FreeColourTracks(void *group);
extern int Object3d_FreeMatrixTracks(void *group);
extern int Object3d_FreeTextureTracks(void *list);
extern int Object3d_FreeVisibilityTracks(void *list);
extern int Object3d_FreeColourStates(void *block);
extern int Object3d_FreeMatrixStates(void *block);
extern int Object3d_FreeTextureStates(void *block);
extern int Object3d_FreeVisibilityStates(void *block);

typedef struct Obj {
    char _p0[0x80];
    void *f80; /* 0x80 */
    char _p1[0x88 - 0x84];
    void *f88; /* 0x88 */
    void *f8c; /* 0x8c */
    void *f90; /* 0x90 */
    void *f94; /* 0x94 */
    void *f98; /* 0x98 */
    char _p2[0xa0 - 0x9c];
    void *fa0; /* 0xa0 */
    void *fa4; /* 0xa4 */
    void *fa8; /* 0xa8 */
    char _p3[0x274 - 0xac];
    void *f274; /* 0x274 */
    char _p4[0x280 - 0x278];
    void *f280; /* 0x280 */
} Obj;

int Object3d_FreeResources(Obj *p) {
    if (!p) {
        return 0;
    }
    if (p->f274) {
        Task_InvokeLocked(p->f274);
    }
    if (p->f280) {
        Task_InvokeLocked(p->f280);
    }
    Object3d_FreeModelArrays(p);
    Object3d_FreeNodeAnimation(p->f80);
    Object3d_FreeColourTracks(p->f90);
    Object3d_FreeMatrixTracks(p->f88);
    Object3d_FreeTextureTracks(p->f98);
    Object3d_FreeVisibilityTracks(p->fa4);
    Object3d_FreeColourStates(p->f94);
    Object3d_FreeMatrixStates(p->f8c);
    Object3d_FreeTextureStates(p->fa0);
    Object3d_FreeVisibilityStates(p->fa8);
    return 1;
}
