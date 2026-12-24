typedef struct {
    char pad[0xb64];
    int state;
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
} State_02000f84;

extern State_02000f84 gSharedState;
extern char data_02102c60[];
extern int Scene_RequestByMode(int idx);

void Scene_StartNext(void) {
    gSharedState.state++;
    *(int *)data_02102c60 = Scene_RequestByMode(gSharedState.state);
    gSharedState.f6c = 0;
    gSharedState.f70 = 0;
    gSharedState.f74 = 0;
    gSharedState.f78 = 0;
}
