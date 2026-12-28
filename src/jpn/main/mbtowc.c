typedef int (*Fn)(unsigned short *, const char *, unsigned int);

typedef struct {
    Fn fn0;
} Inner_02102958;

typedef struct {
    char pad[8];
    Inner_02102958 *inner;
} Outer_02102958;

extern Outer_02102958 data_02102878;

int mbtowc(unsigned short *dst, const char *src, unsigned int length) {
    return data_02102878.inner->fn0(dst, src, length);
}
