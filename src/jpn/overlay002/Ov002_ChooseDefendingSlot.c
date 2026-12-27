/* Ov002_ChooseDefendingSlot: sibling of 022446ec (different helper). */
struct F02244fc4Pool {
    int f0;
    int f4;
    char pad[0x18];
    int f20;
};

extern struct F02244fc4Pool gOv002_Battle;
extern void Ov002_AddTarget(int effect, int player, int slot);

int Ov002_ChooseDefendingSlot(int arg) {
    Ov002_AddTarget(arg, gOv002_Battle.f4, gOv002_Battle.f20);
    return 1;
}
