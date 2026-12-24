/* Duelist_IsValid: range predicate on an int arg with a seemingly-dead
 * call to the state getter. Returns 1 iff 0 < n < 100, else 0.
 *
 * 10 ARM instructions, 0x28 bytes.
 *
 * The `bl GetSystemWork` is emitted despite its return being unused.
 * mwcc treats extern functions as opaque (no pure/const attribute),
 * so a statement-level call survives DCE even when the result is
 * discarded. The source is likely a literal `GetSystemWork();` line
 * that the author kept for initialization-assertion side effects, or
 * a pattern like `(void)GetSystemWork();` stripped in a cleanup pass.
 * Either form compiles to the same bytes; the `void`-cast form is
 * marginally more explicit.
 */

extern char *GetSystemWork(void);

int Duelist_IsValid(int n) {
    (void)GetSystemWork();
    if (n >= 100) goto zero;
    if (n > 0) return 1;
zero:
    return 0;
}
