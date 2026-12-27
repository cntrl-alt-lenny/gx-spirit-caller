extern int GsQuery_RemoveServer(void *list, int key);

void func_02067ae0(void *self, int param2) {
    if (GsQuery_RemoveServer((char *)self + 8, param2) != 0) {
        return;
    }
    GsQuery_RemoveServer((char *)self + 0x14, param2);
}
