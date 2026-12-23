/* func_0201bb64: dispatches to func_ov000_021b2e78(&data_020c5c04),
 * stashes the return pointer in state[0x810], returns 1.
 *
 * 8 ARM instructions + 1 pool word, 0x24 bytes.
 */

extern char *GetSystemWork(void);
extern void *func_ov000_021b2e78(const char *name);
extern char data_020c5c04[];

int func_0201bb64(void) {
    char *state = GetSystemWork();
    *(void **)(state + 0x810) = func_ov000_021b2e78(data_020c5c04);
    return 1;
}
