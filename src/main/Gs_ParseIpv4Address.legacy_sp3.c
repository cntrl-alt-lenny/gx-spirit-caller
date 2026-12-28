extern int SOC_InetAtoN(void *p, int *out);

/* The address that the text "a.b.c.d" names, or -1. */
int Gs_ParseIpv4Address(char *text) {
    int out;
    if (SOC_InetAtoN(text, &out) == 0) {
        return -1;
    }
    return out;
}
