/* gSceneModeTargets (232 bytes, 4-aligned): StateMain handler-index table.
 * Sole reader: src/main/Scene_RequestByMode.c:14,27,31,40 ("StateMain_GetHandler
 * ByIndex"). Flat int[58]:
 *   v = gSceneModeTargets[idx];
 *   v == -1        -> sentinel, no handler
 *   v & 0xff000000 -> v is itself a raw code/data address; return as-is
 *   else           -> v indexes gSceneTable[] (16B structs, 44 entries,
 *                      already carved, delinks.txt:20334-20336)
 * Element [0] is a genuine relocation (relocs.txt:19348 from:0x020c3bc0
 * kind:load to:0x02000c44) to the already-matched Scene_ReturnOne
 * (`return 1;`) -- confirms the tagged-union reading above.
 * Callers: src/main/Scene_ReturnToPrevious.s:40, Scene_StartNext.s:16,
 * Scene_Run.s:274 (bl Scene_RequestByMode).
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
extern int Scene_ReturnOne(void);

int gSceneModeTargets[58] = {
    (int)Scene_ReturnOne, 12, 24, -1, 14, -1, 15, -1, 16, -1,
    5, -1, 8, -1, 7, -1, 9, -1, 10, -1,
    11, -1, 2, -1, 18, -1, 19, -1, 20, -1,
    21, -1, 23, -1, 25, -1, 26, -1, 37, -1,
    33, -1, 28, -1, 29, -1, 31, -1, 32, -1,
    27, -1, 4, -1, 34, -1, 35, -1,
};
