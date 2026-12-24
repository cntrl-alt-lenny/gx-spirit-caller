/* func_0202b43c: thunk — tail-call `Card_HasSameName(0xfa7, arg)`.
 *
 *     ldr  ip, .L_0202b44c              ; ip = &Card_HasSameName
 *     mov  r1, r0                        ; r1 = r0 (arg shift)
 *     ldr  r0, .L_0202b450                ; r0 = 0xfa7 (const id)
 *     bx   ip
 * .L_0202b44c: .word Card_HasSameName
 * .L_0202b450: .word 0xfa7
 *
 * 4 insns + 2 pool words = 0x18 bytes.
 *
 * Sibling of `func_0202b454` (0xfc9), `func_0202b46c` (0xfe4),
 * `func_0202b484` (0x10f4), `func_0202b49c` (0x12e5) — same thunk
 * shape, different id constants.
 *
 * The indirect tail call via `ldr ip, =sym; bx ip` is peculiar —
 * direct `b Card_HasSameName` would also reach (11KB delta). mwcc at
 * -O4 may emit this form for tail-calls where the callee is in a
 * different source object but same section. Testing to see whether
 * C produces the expected shape.
 */

extern int Card_HasSameName(int id, int arg);

int func_0202b43c(int arg) {
    return Card_HasSameName(0xfa7, arg);
}
