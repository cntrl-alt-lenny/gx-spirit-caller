/* Save_Init: helper1 + bitfield merge + 2 void helpers.
 *
 *     push {r3, lr}
 *     bl Save_GetConsoleLanguage
 *     ldr r1, [pool]; and r0, r0, #7
 *     ldr r2, [r1, #0x14]; bic r2, r2, #7
 *     orr r0, r2, r0; str r0, [r1, #0x14]
 *     bl Save_CheckBackup
 *     bl Save_ResetData
 *     pop
 */
struct F02007ff4 {
    char pad[0x14];
    int f14;
};

extern struct F02007ff4 gSaveState;
extern int Save_GetConsoleLanguage(void);
extern int Save_CheckBackup(void);
extern void Save_ResetData(void);

void Save_Init(void) {
    gSaveState.f14 = (gSaveState.f14 & ~7) | (Save_GetConsoleLanguage() & 7);
    Save_CheckBackup();
    Save_ResetData();
}
