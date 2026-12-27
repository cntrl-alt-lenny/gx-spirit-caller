extern unsigned short data_02101ec4[2];
extern int has_method(unsigned char *p, int count, int stride, int target);

unsigned short select_method(void *a, int b, int c) {
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (has_method(a, b, c, data_02101ec4[i])) {
            return data_02101ec4[i];
        }
    }
    return 0;
}
