/* func_02081394: 2D table lookup data_020bee08[p[1]][p[0]] (int[][4]).
 * row stride 16 (lsl#4), col stride 4 (lsl#2). */

extern int data_020bee08[][4];

int func_02081394(unsigned char *p) {
    return data_020bee08[p[1]][p[0]];
}
