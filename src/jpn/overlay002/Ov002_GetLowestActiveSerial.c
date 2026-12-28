/* Ov002_GetLowestActiveSerial: per-player minimum ignoring zeros — query both players
 * via Ov002_GetLowestActiveSerialOf; if either is zero return the other, else the min. */
extern int Ov002_GetLowestActiveSerialOf(int player, int cardId);
int Ov002_GetLowestActiveSerial(int arg0) {
    int a = Ov002_GetLowestActiveSerialOf(0, arg0);
    int b = Ov002_GetLowestActiveSerialOf(1, arg0);
    if (a == 0)
        return b;
    if (b == 0)
        return a;
    if (a >= b)
        a = b;
    return a;
}
