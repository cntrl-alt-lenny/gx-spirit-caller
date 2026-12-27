struct W {
    void *inner;
};

void NNS_SndPlayerSetSeqNo(struct W *w, unsigned short v) {
    void *p = w->inner;
    if (p) {
        *(unsigned short *)((char *)p + 0x34) = 1;
        *(unsigned short *)((char *)w->inner + 0x38) = v;
    }
}
