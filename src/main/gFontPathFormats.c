/* jump_table (2 pointers, 0x8 bytes) */
extern char gFontBinPathFormat;
extern char gLcFontPathFormat;

void *gFontPathFormats[2] = {
    &gFontBinPathFormat,
    &gLcFontPathFormat,
};
