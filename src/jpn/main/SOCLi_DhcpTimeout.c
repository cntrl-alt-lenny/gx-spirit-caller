extern unsigned int gSOCLi_DhcpState;

void SOCLi_DhcpTimeout(void) {
    gSOCLi_DhcpState |= 0x2;
}
