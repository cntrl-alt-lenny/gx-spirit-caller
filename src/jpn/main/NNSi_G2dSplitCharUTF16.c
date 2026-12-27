unsigned short NNSi_G2dSplitCharUTF16(unsigned short **pp) {
    unsigned short *p = *pp;
    unsigned short v = *p++;
    *pp = p;
    return v;
}
