/* Scene_SetFunction: store-arg + zero-4-fields helper. Simple struct-init. */

typedef struct {
    void *f_0;
    char  _pad[0xb68];
    int   f_b6c;
    int   f_b70;
    int   f_b74;
    int   f_b78;
} state_020057dc_t;

extern state_020057dc_t gSharedState;

void Scene_SetFunction(void *arg) {
    gSharedState.f_0 = arg;
    gSharedState.f_b6c = 0;
    gSharedState.f_b70 = 0;
    gSharedState.f_b74 = 0;
    gSharedState.f_b78 = 0;
}
