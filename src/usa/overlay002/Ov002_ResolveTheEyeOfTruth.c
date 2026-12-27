/* Ov002_ResolveTheEyeOfTruth: 2-helper sequence; return 0.
 *
 *   helper1(1-bit0, 1); helper2(60); return 0
 */

struct F0221a214_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F0221a214_Self {
    unsigned short pad0;
    struct F0221a214_F2 f2;
};

extern void Ov002_QueueSetHandOpen(unsigned int player, unsigned int open);
extern void Ov002_QueueWait(unsigned int threshold);

int Ov002_ResolveTheEyeOfTruth(struct F0221a214_Self *self) {
    Ov002_QueueSetHandOpen(1 - self->f2.bit0, 1);
    Ov002_QueueWait(60);
    return 0;
}
