void GsReport_SwapBytes(unsigned char *a, unsigned char *b) {
    unsigned char tmp_a = *a;
    unsigned char tmp_b = *b;
    *a = tmp_b;
    *b = tmp_a;
}
