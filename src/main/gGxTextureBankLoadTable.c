/* Where GX_LoadTex writes textures, in units of 0x1000 bytes; GX_BeginLoadTex looks up the row of
 * the current banks. The banks may not follow each other, so there can be two parts. */
typedef struct {
    unsigned short first;     /* address */
    unsigned short second;    /* address of the second part, or 0 */
    unsigned short firstSize; /* where there are two parts */
} TexLoadParts;

/* One row for each set of banks holding textures: bit 0 is bank A, up to bit 3 for bank D. */
const TexLoadParts gGxTextureBankLoadTable[16] = {
    { 0, 0, 0 },
    { 0x6800, 0, 0 },         /* A */
    { 0x6820, 0, 0 },         /* B */
    { 0x6800, 0, 0 },         /* AB */
    { 0x6840, 0, 0 },         /* C */
    { 0x6800, 0x6840, 0x20 }, /* A C */
    { 0x6820, 0, 0 },         /* BC */
    { 0x6800, 0, 0 },         /* ABC */
    { 0x6860, 0, 0 },         /* D */
    { 0x6800, 0x6860, 0x20 }, /* A D */
    { 0x6820, 0x6860, 0x20 }, /* B D */
    { 0x6800, 0x6860, 0x40 }, /* AB D */
    { 0x6840, 0, 0 },         /* CD */
    { 0x6800, 0x6840, 0x20 }, /* A CD */
    { 0x6820, 0, 0 },         /* BCD */
    { 0x6800, 0, 0 },         /* ABCD */
};
