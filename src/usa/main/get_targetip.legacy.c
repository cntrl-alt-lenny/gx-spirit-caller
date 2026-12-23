/* get_targetip: probe-then-default. Return ip_islocal(a0) when it is
 * non-zero (keeping a0), else the global default. STYLE-A: the orig epilogue
 * is `pop {r4,lr}; bx lr` -> legacy mwcc 1.2/sp2p3 (.legacy.c), not 2.0. */
extern int data_0219ee18;
extern int ip_islocal(int);

int get_targetip(int a0) {
    if (ip_islocal(a0)) return a0;
    return data_0219ee18;
}
