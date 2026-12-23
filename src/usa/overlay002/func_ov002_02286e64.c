struct F02286f74_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F02286f74_Self {
    unsigned short f0;
    struct F02286f74_F2 f2;
};

extern int func_ov002_02280870(unsigned int bit);
extern int func_ov002_021f153c(unsigned int bit);  /* helper2 takes this fn-ptr */
extern int func_ov002_02257790(void *self, int (*fn)());

int func_ov002_02286e64(struct F02286f74_Self *self) {
    if (func_ov002_02280870(self->f2.bit0) < 0) return 0;
    return func_ov002_02257790(self, func_ov002_021f153c) >= 2;
}
