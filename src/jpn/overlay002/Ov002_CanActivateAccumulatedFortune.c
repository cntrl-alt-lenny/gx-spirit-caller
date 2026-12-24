struct Self {
    unsigned short id;
    unsigned short b0 : 1;
};
extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf09c[];
extern int func_ov002_0220dc44(int a, int b);

int Ov002_CanActivateAccumulatedFortune(struct Self *self, int b)
{
    if (*(int *)(data_ov002_022ce1a8 + 0x484) + 1 < 4)
        return 0;
    if (func_ov002_0220dc44((int)self, b)) {
        return *(unsigned int *)(data_ov002_022cf09c + (self->b0 & 1) * 0x868) >= 2;
    }
    return 0;
}
