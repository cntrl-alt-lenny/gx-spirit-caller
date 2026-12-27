struct S {
    int f0;
    char pad4[0x78];
    char *f7c;
    int f80;
    char pad84[0x400];
    int f484;
    char pad488[0x28];
    int f4b0;
};
extern void GsMem_Free(void *block);
extern int Gs_CloseSocket(int socket);
extern void func_0206aacc(struct S *p);
extern void func_0206ab3c(struct S *p);
void GsServerList_Disconnect(struct S *p) {
    if (p->f7c != 0) GsMem_Free(p->f7c);
    p->f7c = 0;
    p->f80 = 0;
    if (p->f4b0 != -1) Gs_CloseSocket(p->f4b0);
    p->f4b0 = -1;
    p->f0 = 1;
    func_0206aacc(p);
    p->f484 = -1;
    func_0206ab3c(p);
}

