struct State {
    char pad[0x98];
    unsigned flags;
};

struct Ov000Task {
    struct State state;
    unsigned f9c;
};

struct TaskArgs {
    int index;
    int id;
};

extern struct Ov000Task data_ov000_021c9c18[2];
extern void func_ov000_021ac8b0(struct State *s, int id, int value);

int func_ov000_021b22f4(struct TaskArgs *args) {
    func_ov000_021ac8b0(&data_ov000_021c9c18[args->index].state, args->id, 0x200);
    return 1;
}
