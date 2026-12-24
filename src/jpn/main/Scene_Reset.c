/* Scene_Reset: clear three global fields (different bases), then tail-call
 * Scene_SetFunction with Scene_Run as its argument.
 *
 *   str ip,[gSave,#0xa38]   ; r3 base
 *   str ip,[data_02102b80,#0]       ; r2 base
 *   str ip,[gSharedState,#0xb64]   ; r1 base
 *   bl  Scene_SetFunction               ; r0 = Scene_Run
 */
extern char data_02102b80[];
extern char gSharedState[];
extern char gSave[];
extern int Scene_Run(void);
extern void Scene_SetFunction(void *fn);

void Scene_Reset(void) {
    *(int *)(gSave + 0xa38) = 0;
    *(int *)(data_02102b80) = 0;
    *(int *)(gSharedState + 0xb64) = 0;
    Scene_SetFunction(Scene_Run);
}
