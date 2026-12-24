/* Story_LoadGoHomeScript: dispatches to Ov000_LoadScriptByName(&data_020c5c04),
 * stashes the return pointer in state[0x810], returns 1.
 *
 * 8 ARM instructions + 1 pool word, 0x24 bytes.
 */

extern char *GetSystemWork(void);
extern void *Ov000_LoadScriptByName(const char *name);
extern char data_020c5c04[];

int Story_LoadGoHomeScript(void) {
    char *state = GetSystemWork();
    *(void **)(state + 0x810) = Ov000_LoadScriptByName(data_020c5c04);
    return 1;
}
