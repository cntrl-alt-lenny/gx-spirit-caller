/* func_02021bb8: increment `*data_02197354`, return 1.
 *
 * mwcc materialises the constant return value `1` into r0 *first*
 * (before the read-modify-write), keeping r2 free as the increment
 * scratch — distinct from OSi_GetUnusedThreadId's pre-increment-
 * returns-new-value shape (which puts the value in r0).
 */

extern unsigned int data_02197354;

int func_02021bb8(void) {
    data_02197354 += 1;
    return 1;
}
