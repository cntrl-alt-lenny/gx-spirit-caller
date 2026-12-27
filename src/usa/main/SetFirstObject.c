/* SetFirstObject: seed a node — clear the (a1+idx) slot pair (idx = a0->fa u16),
 * point a0->f0/f4 at a1, bump the a0->f8 count. */
void SetFirstObject(int *list, char *object) {
    int idx = *(unsigned short *)((char *)list + 10);

    *(int *)(object + idx + 4) = 0;
    *(int *)(object + idx) = 0;
    list[0] = (int)object;
    list[1] = (int)object;
    *(unsigned short *)((char *)list + 8) += 1;
}
