/* Ov002_CanActivatePenaltyGame: C-39f (1-bit0)-indexed 0x868-table -> v == 4. */
typedef unsigned short u16;
struct S0220a10c { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf178[];
int Ov002_CanActivatePenaltyGame(struct S0220a10c *self) {
    int v = *(int *)(data_ov002_022cf178 + ((1 - self->bit0) & 1) * 0x868);
    return v == 4;
}
