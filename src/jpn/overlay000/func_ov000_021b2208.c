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

extern struct Ov000Task data_ov000_021c9b38[2];
extern void func_ov000_021ac7d0(struct State *s, int id, int value);

int func_ov000_021b2208(struct TaskArgs *args) {
    func_ov000_021ac7d0(&data_ov000_021c9b38[args->index].state, args->id, 0x200);
    return 1;
}
