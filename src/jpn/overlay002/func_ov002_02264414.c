/* func_ov002_02264414: tail-call into func_ov002_022630cc(1 - a, 0x1540). */

extern int func_ov002_022630cc(int a, int b);

int func_ov002_02264414(int a) {
    return func_ov002_022630cc(1 - a, 0x1540);
}
