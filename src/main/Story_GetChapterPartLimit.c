/* Story_GetChapterPartLimit: byte-lookup table[arg - 1]. */

extern unsigned char data_020b59a0[];

unsigned int Story_GetChapterPartLimit(int idx) {
    return data_020b59a0[idx - 1];
}
