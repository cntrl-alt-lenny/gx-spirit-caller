/* Ov002_ResolveSkullDescoveryKnight: countdown loop `while (o->f14-- != 0) arg1 -= 0x18;`
 * then tail-call Ov002_ResolveNegateAndDestroyAcrossAreas(o, arg1). The compiler hoists the
 * first read+decrement+test ahead of the loop (peels the while-test),
 * matching the raw disassembly's pre-loop read/store/cmp block. */
struct S0222ceac { char pad[0x14]; int f14; };
struct Ov002Effect;
extern int Ov002_ResolveNegateAndDestroyAcrossAreas(struct S0222ceac *self, void *other);

int Ov002_ResolveSkullDescoveryKnight(struct S0222ceac *o, char *arg1) {
    while (o->f14-- != 0) {
        arg1 -= 0x18;
    }
    return Ov002_ResolveNegateAndDestroyAcrossAreas(o, arg1);
}
