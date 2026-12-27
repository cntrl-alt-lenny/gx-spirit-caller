/* Report each completion once. Both addresses refer to the same saved flags. */
/* Same as Tutorial_TakeCompleted, for the halfwords at +0xd2 and data_0210672e. */
extern unsigned short data_0210665c[];
extern unsigned short data_0210672e[];
struct Completion {
    unsigned short complete : 4;
    unsigned short reported : 4;
    unsigned short rest : 8;
};

int Puzzle_TakeCompleted(int difficulty) {
    struct Completion *src = (struct Completion *)((char *)data_0210665c + 0xd2);
    int firstReport = 0;

    if (src->complete & (1 << difficulty)) {
        if (!(src->reported & (1 << difficulty))) {
            firstReport = 1;
        }
    }
    if (firstReport) {
        struct Completion *dst = (struct Completion *)data_0210672e;

        dst->reported |= 1 << difficulty;
    }
    return firstReport;
}
