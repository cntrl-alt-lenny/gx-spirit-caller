/* func_0208147c: 2D table lookup data_020beefc[p[1]][p[0]] (int[][4]).
 * row stride 16 (lsl#4), col stride 4 (lsl#2). */

extern int data_020beefc[][4];

int func_0208147c(unsigned char *p) {
    return data_020beefc[p[1]][p[0]];
}
