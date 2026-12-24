typedef struct {
    char pad[0xb84];
    int f_b84, f_b88;
    char pad_b8c[0x14];
    int f_ba0;
    char pad_ba4[0xc];
    int f_bb0, f_bb4;
    char pad_bb8[4];
    int f_bbc, f_bc0, f_bc4, f_bc8;
    char pad_bcc[0x6c];
    int f_c38, f_c3c, f_c40, f_c44, f_c48;
} State;
extern State gSharedState;
extern int Duelist_ChooseDeck(int a, int b);
void Duel_SetUpStory(int a, int b, int c) {
    gSharedState.f_ba0 = 0;
    gSharedState.f_bbc = 0;
    gSharedState.f_bc0 = a;
    gSharedState.f_bc4 = 0;
    gSharedState.f_bc8 = Duelist_ChooseDeck(a, 0);
    gSharedState.f_bb0 = 0;
    gSharedState.f_bb4 = -1;
    gSharedState.f_c3c = 0;
    gSharedState.f_c48 = 2;
    gSharedState.f_c40 = 0;
    gSharedState.f_c44 = 1;
    gSharedState.f_c38 = 0;
    gSharedState.f_b88 = b;
    gSharedState.f_b84 = c;
}


