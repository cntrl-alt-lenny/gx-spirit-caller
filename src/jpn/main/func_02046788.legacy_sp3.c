/* func_02046788: zero two regions via Fill32 — `data_0219da14` (128 bytes) and `data_0219da94` (256
 * bytes). Style A push + Style B pop = sp3 signature.
 */

extern void Fill32(int v, void *dst, int size);
extern char data_0219da14[];
extern char data_0219da94[];

void func_02046788(void) {
    Fill32(0, data_0219da14, 0x80);
    Fill32(0, data_0219da94, 0x100);
}
