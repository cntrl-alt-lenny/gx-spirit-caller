/* Ov002_IsZoneEmptyAndUsable: if player (arg0&1)'s row arg1 slot has a nonzero id,
 * fail (0); else return whether Ov002_IsZoneUsable(arg0, arg1) reports ready.
 * Both args pass through to the callee (keeps r0/r1 reserved). */
struct slot { unsigned int id : 13; };
extern char data_ov002_022cf08c[];
extern int Ov002_IsZoneUsable(int side, int slot);
int Ov002_IsZoneEmptyAndUsable(int arg0, int arg1) {
    char *base = data_ov002_022cf08c + (arg0 & 1) * 0x868;
    if (((struct slot *)(base + arg1 * 20 + 48))->id != 0)
        return 0;
    return Ov002_IsZoneUsable(arg0, arg1) != 0;
}
