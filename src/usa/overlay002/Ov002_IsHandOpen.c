/* Ov002_IsHandOpen: indexed-table bit read (unsigned >> for lsr). */
extern char gOv002_Duel_PlayerFlags[];
int Ov002_IsHandOpen(int a0) {
    return (*(unsigned int *)(gOv002_Duel_PlayerFlags + (a0 & 1) * 0x868) >> 1) & 1;
}
