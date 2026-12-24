/* Save_DeleteAll: 7-call sequence with conditional 50-iter loop + final field set.
 *
 *     push  {r4, lr}
 *     bl    Save_ResetData
 *     bl    func_02034a68
 *     bl    Save_Exists
 *     cmp   r0, #0x0
 *     beq   .L_02008580
 *     bl    Save_EraseBlocks
 *     bl    Save_EraseFriends
 *     mov   r4, #0x0
 *   .L_02008580_loop:
 *     mov   r0, r4
 *     bl    Save_EraseRecipe
 *     add   r4, r4, #0x1
 *     cmp   r4, #0x32
 *     blt   .L_02008580_loop
 *   .L_02008580:
 *     ldr   r0, .L_02008594       ; r0 = gSaveState
 *     mvn   r1, #0x0
 *     str   r1, [r0, #0xc]
 *     mov   r0, #0x1
 *     pop   {r4, pc}
 */

extern void Save_ResetData(void);
extern int func_02034a68(void);
extern int  Save_Exists(void);
extern int Save_EraseBlocks(void);
extern int Save_EraseFriends(void);
extern int  Save_EraseRecipe(int i);

typedef struct {
    char _pad0[0xc];
    int  f_c;
} state_02104f3c_t;
extern state_02104f3c_t gSaveState;

int Save_DeleteAll(void) {
    Save_ResetData();
    func_02034a68();
    if (Save_Exists()) {
        int i;
        Save_EraseBlocks();
        Save_EraseFriends();
        for (i = 0; i < 0x32; i++) {
            Save_EraseRecipe(i);
        }
    }
    gSaveState.f_c = -1;
    return 1;
}
