extern int gGatewayIpAddress;
extern int ip_islocal(unsigned int ip);

int get_targetip(int address) {
    if (ip_islocal(address)) {
        return address;
    }
    return gGatewayIpAddress;
}
