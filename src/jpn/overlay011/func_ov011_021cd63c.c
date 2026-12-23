extern char data_ov011_021d3f20[];
struct Selection {
    unsigned int unused : 5;
    unsigned int col : 4;
    unsigned int row : 4;
    unsigned int rest : 19;
};
struct State {
    char pad0[0x214];
    void *handle;
    char pad1[0x50];
    struct Selection selection;
};
extern struct State data_ov011_021d3f5c;
extern int func_ov011_021cd61c(int row, int col);
extern int func_ov000_021b3718(void *path, int a, int b, int c);

int func_ov011_021cd63c(void) {
    struct State *s = &data_ov011_021d3f5c;
    if (*(int *)(data_ov011_021d3f20 + 0x2a0) == 0) {
        return func_ov011_021cd61c(s->selection.row, s->selection.col);
    } else {
        return func_ov000_021b3718(s->handle, 0, 0x1000, 0x80);
    }
}
