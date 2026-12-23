/* Ov015_RegisterCallbacks: register the overlay's two callback records with the
 * host. (ov015_core.h) */
extern void NNS_G2dInitImageProxy(void *);
extern void NNS_G2dInitImagePaletteProxy(void *);
extern char data_ov015_021b5ce4[];
extern char data_ov015_021b5cd0[];
void Ov015_RegisterCallbacks(void) {
    NNS_G2dInitImageProxy(data_ov015_021b5ce4);
    NNS_G2dInitImagePaletteProxy(data_ov015_021b5cd0);
}
