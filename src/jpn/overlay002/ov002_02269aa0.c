extern int Ov002_RunLinkEffectRequests(void);

int Ov002_RunRemoteTurn(void) {
    Ov002_RunLinkEffectRequests();
    return 0;
}
