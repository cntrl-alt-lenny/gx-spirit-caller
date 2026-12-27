void DGT_Hash1Reset(unsigned int *ctx) {
    ctx[0] = 0x67452301;
    ctx[1] = 0xefcdab89;
    ctx[2] = 0x98badcfe;
    ctx[3] = 0x10325476;
    ctx[4] = 0;
    ctx[5] = 0;
}
