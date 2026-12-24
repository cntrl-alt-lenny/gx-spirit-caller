/* Ov002_LacksPlayerEffect1A1B: helper-call + bool-inverse. Returns 1 iff helper
 * returns 0.
 */

extern int Ov002_SlotHasEffect(int a, int b, int c);

int Ov002_LacksPlayerEffect1A1B(int arg) {
    return Ov002_SlotHasEffect(arg, 0xb, 0x1a1b) == 0;
}
