struct Self {
    unsigned short id;
    unsigned short player:1;
    unsigned short rest:15;
};
struct State {
    char pad[0x5a8];
    int step;
};
extern struct State data_ov002_022ce288;
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_SendSlotsToGrave(int a, int b);
extern int Ov002_GetFittingSlotsInCurrentMode(int effect);
extern int Ov002_ResolveSummonNamedListChoice(struct Self *effect, int previous);

int Ov002_ResolveContact(struct Self *self, int unused) {
    int result;
    if (data_ov002_022ce288.step == 0x80) {
        if (Ov002_CanSpecialSummon(self->player) == 0)
            return 0;
        if (Ov002_SendSlotsToGrave((int)self, Ov002_GetFittingSlotsInCurrentMode((int)self)) != 0)
            return 0x7f;
        return 0;
    }
    data_ov002_022ce288.step++;
    result = Ov002_ResolveSummonNamedListChoice(self, unused);
    if (result != 0)
        return result - 1;
    return 0;
}


