/* Ov002_CanActivateDeFusion: returns 1 iff `gOv002_Chain.f_5c8 == 0`. */

typedef struct {
    char _pad[0x5c8];
    int  f_5c8;
} state_022ce288_t;

extern state_022ce288_t gOv002_Chain;

int Ov002_CanActivateDeFusion(void) {
    return gOv002_Chain.f_5c8 == 0;
}
