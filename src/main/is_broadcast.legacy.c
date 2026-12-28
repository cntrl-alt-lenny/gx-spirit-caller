/* is_broadcast(arg): r = 0; if (ip_islocal()) {
 *   inv = ~gSubnetMask; if ((inv & arg) == inv) r = 1; } return r. */
extern int gSubnetMask;
extern int ip_islocal(unsigned int ip);

int is_broadcast(int address) {
    int r = 0;

    if (ip_islocal(address) != 0) {
        int inv = ~gSubnetMask;

        if ((inv & address) == inv) {
            r = 1;
        }
    }
    return r;
}
