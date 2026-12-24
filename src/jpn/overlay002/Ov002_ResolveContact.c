struct Self {
    unsigned short id;
    unsigned short player:1;
    unsigned short rest:15;
};
struct State {
    char pad[0x5a8];
    int step;
};
extern struct State data_ov002_022ce1a8;
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_SendSlotsToGrave(int a, int b);
extern int func_ov002_022575f0(int arg0);
extern int func_ov002_02211a74(struct Self *self, int unused);

int Ov002_ResolveContact(struct Self *self, int unused) {
    int result;
    if (data_ov002_022ce1a8.step == 0x80) {
        if (Ov002_CanSpecialSummon(self->player) == 0)
            return 0;
        if (Ov002_SendSlotsToGrave((int)self, func_ov002_022575f0((int)self)) != 0)
            return 0x7f;
        return 0;
    }
    data_ov002_022ce1a8.step++;
    result = func_ov002_02211a74(self, unused);
    if (result != 0)
        return result - 1;
    return 0;
}
