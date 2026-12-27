/* Report each completion once. Both addresses refer to the same saved flags. */
extern unsigned short data_0210665c[];
extern unsigned short data_0210672c[];
struct Completion {
    unsigned short complete : 4;
    unsigned short reported : 4;
    unsigned short rest : 8;
};

int Tutorial_TakeCompleted(int part) {
    struct Completion *src = (struct Completion *)((char *)data_0210665c + 0xd0);
    int firstReport = 0;

    if (src->complete & (1 << part)) {
        if (!(src->reported & (1 << part))) {
            firstReport = 1;
        }
    }
    if (firstReport) {
        struct Completion *dst = (struct Completion *)data_0210672c;

        dst->reported |= 1 << part;
    }
    return firstReport;
}
