struct s_02095c18_elem {
    int f0;
    int f4;
    char f8;
    char _pad[3];
};
extern struct s_02095c18_elem data_021a8220[8];

void SND_AlarmInit(void) {
    int i = 0;
    int zero = i;
    struct s_02095c18_elem *p = data_021a8220;

    for (; i < 8; i++) {
        p->f0 = zero;
        p->f4 = zero;
        p->f8 = (char)zero;
        p++;
    }
}
