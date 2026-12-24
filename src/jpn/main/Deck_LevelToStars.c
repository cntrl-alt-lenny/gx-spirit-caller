/* Deck_LevelToStars: signed division-by-40 via magic multiplier, returns
 * (arg*4 + 20) / 40 + 1, with early zero return on arg == 0.
 *
 * Equivalent to `(arg + 5) / 10 + 1` semantically — but mwcc only
 * emits the exact baserom `asr #4` shift (combining the 32-bit high
 * word with `/16`) from the divide-by-40 form. Writing `/ 10` gets
 * a `asr #2` (divide-by-4 of the high word) which differs in one
 * instruction byte.
 *
 * 15 ARM instructions, 0x3c bytes.
 */

extern char *GetSystemWork(void);

int Deck_LevelToStars(int arg) {
    int n;
    (void)GetSystemWork();
    if (arg == 0) return 0;
    n = arg * 4 + 20;
    return (n / 40) + 1;
}
