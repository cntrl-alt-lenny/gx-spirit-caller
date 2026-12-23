/* func_ov002_0220d68c: Sibling of 0220d504 with inverted polarity. */

struct F0220d77c_F2 {
    unsigned short bit0   : 1;
    unsigned short multi5 : 5;
    unsigned short rest   : 10;
};
struct F0220d77c_Self { unsigned short f0; struct F0220d77c_F2 f2; };

extern int func_ov002_021b3dec(unsigned int bit, unsigned int multi, unsigned short f0);
extern int func_ov002_021ff230(struct F0220d77c_Self *self, int arg1);

int func_ov002_0220d68c(struct F0220d77c_Self *self, int arg1) {
    if (func_ov002_021b3dec(self->f2.bit0, self->f2.multi5, self->f0) != 0) return 0;
    return func_ov002_021ff230(self, arg1);
}
