/* calc_checksum: StyleA -> helper2((u16)helper1(a0,a1,0)). */
extern int calc_checksum_do(int a0, int a1, int z);
extern int invert_checksum(unsigned short x);
int calc_checksum(int a0, int a1) {
    return invert_checksum((unsigned short)calc_checksum_do(a0, a1, 0));
}
