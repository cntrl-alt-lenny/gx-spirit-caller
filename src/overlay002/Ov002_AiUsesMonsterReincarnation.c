typedef unsigned short u16;

extern int func_ov002_02281a74(int player);
extern int Ov002_CountInGraveByType(int player, int arg1);
extern int func_ov002_02281994(int player, int id);
extern int Ov002_CountInGrave(int player, int arg1);
extern int Ov002_CountMonstersInHand(int player);

int Ov002_AiUsesMonsterReincarnation(void *self) {
    u16 field2 = *(u16 *)((char *)self + 2);
    int player = (unsigned)(field2 << 31) >> 31;
    if (func_ov002_02281a74(player) == 0) {
        return 0;
    }
    field2 = *(u16 *)((char *)self + 2);
    player = (unsigned)(field2 << 31) >> 31;
    if (Ov002_CountInGraveByType(player, 0x15) != 0) {
        return 1;
    }
    field2 = *(u16 *)((char *)self + 2);
    player = (unsigned)(field2 << 31) >> 31;
    if (func_ov002_02281994(player, 0x18f6) == 0) {
        field2 = *(u16 *)((char *)self + 2);
        player = (unsigned)(field2 << 31) >> 31;
        if (Ov002_CountInGrave(player, 0x18f6) != 0) {
            return 1;
        }
    }
    field2 = *(u16 *)((char *)self + 2);
    player = (unsigned)(field2 << 31) >> 31;
    return Ov002_CountMonstersInHand(player) == 0;
}
