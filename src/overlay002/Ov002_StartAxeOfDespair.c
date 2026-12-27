typedef unsigned short u16;
struct Card { u16 f0; u16 bit0:1; u16 rest:15; };
struct State { char pad[0x5b4]; int state; };
extern struct State data_ov002_022ce288;
extern int Ov002_StartOptionalActivation(struct Card *effect, int previous);
extern void Ov002_RequestTributeChoice(int player, unsigned short excludedLocation, int options);
int Ov002_StartAxeOfDespair(struct Card *self, int arg) {
    switch (data_ov002_022ce288.state) {
    default: {
        int result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        data_ov002_022ce288.state = 10;
        return 0;
    }
    case 10:
        Ov002_RequestTributeChoice(self->bit0, 0xffff, 1);
        ++data_ov002_022ce288.state;
        return 0;
    case 11:
        return 1;
    }
}
