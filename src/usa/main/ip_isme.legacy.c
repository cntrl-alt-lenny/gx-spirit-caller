extern int gOwnIpAddress;
extern int is_broadcast(int address);
extern int is_multicast(unsigned int address);

int ip_isme(int address) {
    int result = 1;
    int third = 1;
    int second = 1;
    int first = 1;

    if (gOwnIpAddress != 0 && address != gOwnIpAddress) {
        first = 0;
    }
    if (first == 0 && address != 0x7f000001) {
        second = 0;
    }
    if (second == 0 && is_broadcast(address) == 0) {
        third = 0;
    }
    if (third == 0 && is_multicast(address) == 0) {
        result = 0;
    }
    return result;
}
