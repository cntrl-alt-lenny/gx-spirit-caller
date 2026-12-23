struct State {
    char pad[0xb7c];
    int current;
    int previous;
};
extern struct State data_02103fcc;
extern int func_0203737c(int a, int b, int c, int d);

int func_ov000_021b29ac(void) {
    int temp = data_02103fcc.previous;
    data_02103fcc.previous = data_02103fcc.current;
    data_02103fcc.current = temp;
    func_0203737c(temp, 1, 0, -1);
    return 1;
}
