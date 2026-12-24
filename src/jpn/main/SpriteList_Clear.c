typedef struct {
    char pad[0xa00];
    short head;
    short tbl[32];
} Pool_02005ca0;

extern Pool_02005ca0 *data_02103c8c[];
extern void SpriteList_HideAll(int which);

void SpriteList_Clear(int which) {
    int i;
    Pool_02005ca0 *p;

    switch (which) {
    case 1:
        p = data_02103c8c[0];
        break;
    case 2:
        p = data_02103c8c[1];
        break;
    default:
        p = 0;
        break;
    }
    for (i = 0; i < 32; i++) {
        p->tbl[i] = -1;
    }
    p->head = 0;
    SpriteList_HideAll(which);
}
