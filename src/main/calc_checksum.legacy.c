extern int calc_checksum_do(int a0, int a1, int sum);
extern int invert_checksum(unsigned short sum);

int calc_checksum(int data, int size) {
    return invert_checksum((unsigned short)calc_checksum_do(data, size, 0));
}
