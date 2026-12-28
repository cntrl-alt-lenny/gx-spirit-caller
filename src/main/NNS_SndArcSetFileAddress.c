typedef struct {
    char  _pad[0x84];
    char *arr_84;
} state_021a5800_inner_t;

extern state_021a5800_inner_t *gSndArcCurrent;

void NNS_SndArcSetFileAddress(unsigned int index, void *address) {
    char *arr = gSndArcCurrent->arr_84;
    *(void **)(arr + index * 16 + 0x14) = address;
}
