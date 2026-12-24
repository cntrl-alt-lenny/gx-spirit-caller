/* Touch_IsHeld: bit 0 of `data_02103c94[0x28]`. Sibling of Touch_IsPressed. */

typedef struct {
    char         _pad_0x00[0x28];
    unsigned int bit_0 : 1;
    unsigned int _hi   : 31;
} state_28_t;

extern state_28_t data_02103c94;

unsigned int Touch_IsHeld(void) {
    return data_02103c94.bit_0;
}
