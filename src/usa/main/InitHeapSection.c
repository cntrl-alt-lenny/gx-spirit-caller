/* InitHeapSection: thunk — `NNS_FndInitList` with r1 = mov #0x0. */

extern int NNS_FndInitList(int a, int b, int c, int d);

int InitHeapSection(int a, int _unused, int c, int d) {
    return NNS_FndInitList(a, 0x0, c, d);
}
