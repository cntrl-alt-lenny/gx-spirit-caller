/* Ov002_CanActivateDeFusion: returns 1 iff `data_ov002_022ce1a8.f_5c8 == 0`. */

typedef struct {
    char _pad[0x5c8];
    int  f_5c8;
} state_022ce288_t;

extern state_022ce288_t data_ov002_022ce1a8;

int Ov002_CanActivateDeFusion(void) {
    return data_ov002_022ce1a8.f_5c8 == 0;
}
