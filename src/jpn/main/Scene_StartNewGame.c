/* Scene_StartNewGame: set field, set flag, call, restore field. */

typedef struct {
    char _pad0[0x3c];
    int  f_3c;
    char _pad1[0xb24];
    int  f_b64;
} state_021040ac_t;

extern state_021040ac_t gSharedState;
extern void Scene_Push(void);

void Scene_StartNewGame(void) {
    gSharedState.f_b64 = 6;
    gSharedState.f_3c = 1;
    Scene_Push();
    gSharedState.f_b64 = 3;
}
