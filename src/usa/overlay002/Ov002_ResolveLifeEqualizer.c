/* Ov002_ResolveLifeEqualizer: D1 with pool literal arg.
 *
 *     bl helper(bit0, 3000); re-read; bl helper(!bit0, 3000); return 0
 *
 * Pool literal 0x00000bb8 = 3000.
 */

struct F022382ec_F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};
struct F022382ec_Self {
    unsigned short pad0;
    struct F022382ec_F2 f2;
};
extern void Ov002_QueueSetLifePoints(unsigned int player, unsigned int lifePoints);

int Ov002_ResolveLifeEqualizer(struct F022382ec_Self *self) {
    Ov002_QueueSetLifePoints(self->f2.bit0, 3000);
    Ov002_QueueSetLifePoints(1 - self->f2.bit0, 3000);
    return 0;
}
