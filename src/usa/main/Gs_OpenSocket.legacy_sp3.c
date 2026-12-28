extern int SOC_OpenSocket(int family, int sel, int protocol);
extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_OpenSocket(int family, int type, int protocol) {
    return Gs_CheckSocketResult(SOC_OpenSocket(family, type, protocol), -1);
}
