/* NNS_SndArcSetFileAddress: indexed-by-16 store at offset 0x14 of stride-16 record.
 *
 * Three-deref store: data global -> p -> arr (at offset 0x84) ->
 * indexed slot. mwcc fuses the index-shift into the add.
 */

typedef struct {
    char  _pad[0x84];
    char *arr_84;
} state_021a5800_inner_t;

extern state_021a5800_inner_t *gSndArcCurrent;

void NNS_SndArcSetFileAddress(int idx, int arg) {
    char *arr = gSndArcCurrent->arr_84;
    *(int *)(arr + idx * 16 + 0x14) = arg;
}
