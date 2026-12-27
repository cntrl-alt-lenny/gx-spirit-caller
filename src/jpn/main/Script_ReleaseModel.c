/* Release an active object using the cleanup routine selected by bit two. */
extern int Script_FreeModelMotions(void *p);
extern int Script_FreeModelResources(void *p);

int Script_ReleaseModel(void *p) {
    unsigned short h;

    if (*(int *)p == 0) {
        return 0;
    }
    h = *(unsigned short *)((char *)p + 0x16a);
    if ((unsigned)(h << 29) >> 31) {
        Script_FreeModelMotions(p);
    } else {
        Script_FreeModelResources(p);
    }
    *(int *)p = 0;
    return 1;
}
