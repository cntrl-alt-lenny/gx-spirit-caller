struct F021ff6d0_F2 {
    unsigned short b0     : 1;
    unsigned short multi5 : 5;
    unsigned short        : 10;
};
struct F021ff6d0_Self {
    unsigned short f0;
    struct F021ff6d0_F2 f2;
};

extern int Ov002_CountTributableMonstersExcept(unsigned int self, int excludeKey);

int Ov002_CanActivateTheLittleSwordsmanOfAile(struct F021ff6d0_Self *self) {
    unsigned int b0 = self->f2.b0;
    return Ov002_CountTributableMonstersExcept(
               b0,
               (unsigned short)((unsigned char)b0 |
                                ((unsigned char)self->f2.multi5 << 8))) > 0;
}
