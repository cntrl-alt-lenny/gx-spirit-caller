extern unsigned int DwcAp_GetState(void);
extern void *DwcAp_GetWorkBlock(int sel);
struct DwcApWork;
extern int DwcAp_TryConnect(struct DwcApWork *work);
extern int DwcAp_PrepareFoundNetwork(struct DwcApWork *work);

int DwcAp_StepAssociation(void) {
    int v = DwcAp_GetState();
    struct DwcApWork *game;

    game = DwcAp_GetWorkBlock(0x10);
    switch (v) {
        case 7:
            v = DwcAp_PrepareFoundNetwork(game);
            break;
        case 8:
            v = DwcAp_TryConnect(game);
            break;
    }
    return v;
}
