/* Story_GetChapterPartLimit: byte-lookup table[arg - 1]. */

extern unsigned char gStoryChapterPartLimits[];

unsigned int Story_GetChapterPartLimit(int idx) {
    return gStoryChapterPartLimits[idx - 1];
}
