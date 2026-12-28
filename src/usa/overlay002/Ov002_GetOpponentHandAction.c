typedef struct {
    char pad[2];
    unsigned short bit0 : 1;
    unsigned short rest : 15;
} Inner_ov002_02216530;

typedef struct {
    char pad[0x48c];
    Inner_ov002_02216530 *ptr;
} Outer_ov002_02216530;

extern Outer_ov002_02216530 gOv002_Chain;

/* A selection filter: any card in the other player's hand may be picked. */
int Ov002_GetOpponentHandAction(int player, int area, int unusedIndex) {
    if (player != gOv002_Chain.ptr->bit0) {
        if (area == 0xb) {
            return 0x800;
        }
    }
    return 0;
}
