/* Same as Tutorial_TakeCompleted, for the halfwords at +0xd2 and data_0210680e. */
extern unsigned short data_0210673c[];
extern unsigned short data_0210680e[];

struct nib { unsigned short lo : 4; unsigned short hi : 4; unsigned short rest : 8; };

int Puzzle_TakeCompleted(int bit)
{
    struct nib *src = (struct nib *)((char *)data_0210673c + 0xd2);
    int ret = 0;

    if (src->lo & (1 << bit)) {
        if (!(src->hi & (1 << bit)))
            ret = 1;
    }
    if (ret) {
        struct nib *dst = (struct nib *)data_0210680e;
        dst->hi |= 1 << bit;
    }
    return ret;
}
