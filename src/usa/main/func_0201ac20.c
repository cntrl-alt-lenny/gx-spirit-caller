/* func_0201ac20: return pointer into data_020b5998 at stride 6,
 * 1-indexed. `data_020b5998 + (arg - 1) * 6`.
 *
 * 8 ARM instructions + 1 pool word, 0x24 bytes.
 *
 * GetSystemWork call is side-effect-only. The 1-indexed stride-6
 * lookup suggests an entry table where each entry is 6 bytes
 * (perhaps a 2-short+2-byte record, or a short + 4-byte code).
 */

extern char *GetSystemWork(void);
extern char data_020b5998[];

char *func_0201ac20(int idx) {
    (void)GetSystemWork();
    return data_020b5998 + (idx - 1) * 6;
}
