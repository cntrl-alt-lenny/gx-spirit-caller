/* OSi_GetUnusedThreadId: pre-increment counter at data_021a62e0; return new value.
 *
 * Register choice (r1 for address, r0 for value) only emerges when the
 * incremented value is also the return value — mwcc keeps the value in
 * r0 so it doesn't need a final `mov r0, rN` before bx lr.
 */

extern unsigned int data_021a62e0;

unsigned int OSi_GetUnusedThreadId(void) {
    return ++data_021a62e0;
}
