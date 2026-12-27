/* Story_GetChapterPartLimit: byte-lookup table[arg - 1]. */

extern unsigned char data_020b58ac[];

unsigned int Story_GetChapterPartLimit(int idx) {
    return data_020b58ac[idx - 1];
}
