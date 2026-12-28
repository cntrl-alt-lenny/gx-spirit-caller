extern int rand(void);
struct S { char pad[0x74]; signed char key[8]; };
void GsServerList_GenerateRequestKey(struct S *p) {
    int i;
    int parity;
    p->key[0] = rand() % 93 + 33;
    parity = 0;
    for (i = 1; i < 8; i++) {
        parity = parity ^ ((i ^ p->key[i-1]) & 1) ^ (p->key[0] & 1) ^ (p->key[0] < 79 ? 1 : 0) ^ (p->key[i-1] < p->key[0] ? 1 : 0);
        p->key[i] = rand() % 93 + 33;
        if ((parity != 0 && (p->key[i] & 1) == 0) || (parity == 0 && (p->key[i] & 1) == 1)) {
            p->key[i]++;
        }
    }
}
