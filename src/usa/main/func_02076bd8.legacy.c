/* func_02076bd8: linear scan of `count` records, big-endian key match.
 *   val = (p[0]<<8)+p[1];  if (stride==3) val = (val<<8)+p[2];
 *   if (val==target) return 1;  p += stride;   ... return 0;
 * stride==3 path is CONDITIONALIZED (ldreqb/addeq), cmp r2,#3 hoisted.
 * i in r4. Shifted operand is operand2 of add (add lr, p1, p0, lsl#8). */
int func_02076bd8(unsigned char *p, int count, int stride, int target) {
    int i;
    for (i = 0; i < count; i++) {
        int val = (p[0] << 8) + p[1];
        if (stride == 3)
            val = (val << 8) + p[2];
        if (val == target)
            return 1;
        p += stride;
    }
    return 0;
}
