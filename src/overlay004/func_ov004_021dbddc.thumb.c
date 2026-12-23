#pragma thumb on
extern int func_0206eccc(int sock, const void *buf, int len, int flags, void *to);
void func_ov004_021dbddc(int sock, const void *buf, int len, int flags, unsigned char *to, int tolen) {
    *to = tolen;
    func_0206eccc(sock, buf, len, flags, to);
}
