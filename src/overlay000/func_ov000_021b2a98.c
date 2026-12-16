struct State {
    char pad[0xb7c];
    int current;
    int previous;
};
extern struct State data_021040ac;
extern int func_020373cc(int a, int b, int c, int d);

int func_ov000_021b2a98(void) {
    int temp = data_021040ac.previous;
    data_021040ac.previous = data_021040ac.current;
    data_021040ac.current = temp;
    func_020373cc(temp, 1, 0, -1);
    return 1;
}
