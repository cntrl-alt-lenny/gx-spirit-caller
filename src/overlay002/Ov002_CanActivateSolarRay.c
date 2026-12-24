/* Ov002_CanActivateSolarRay: helper(bit0, 1); bool tail.
 *
 * Variant V3, size 0x28. Bool-from-helper
 * recipe + arg variant.
 */

struct F0220829c_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F0220829c_Self {
    unsigned short f0;
    struct F0220829c_F2 f2;
};

extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);

int Ov002_CanActivateSolarRay(struct F0220829c_Self *self) {
    return Ov002_CountFaceUpMonstersOfAttribute(self->f2.bit0, 1) > 0;
}
