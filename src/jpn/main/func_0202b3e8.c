/* func_0202b3e8: thunk — tail-call `Card_HasSameName(0xfa7, arg)`.
 *
 * 4 insns + 2 pool words = 0x18 bytes.
 *
 * Sibling of `func_0202b400` (0xfc9), `func_0202b418` (0xfe4),
 * `func_0202b430` (0x10f4), `func_0202b448` (0x12e5) — same thunk
 * shape, different id constants.
 *
 * The indirect tail call via `ldr ip, =sym; bx ip` is peculiar —
 * direct `b Card_HasSameName` would also reach (11KB delta). mwcc at
 * -O4 may emit this form for tail-calls where the callee is in a
 * different source object but same section. Testing to see whether
 * C produces the expected shape.
 */

extern int Card_HasSameName(int id, int arg);

int func_0202b3e8(int arg) {
    return Card_HasSameName(0xfa7, arg);
}
