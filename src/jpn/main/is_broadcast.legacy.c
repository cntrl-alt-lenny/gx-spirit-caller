/* is_broadcast(arg): r = 0; if (ip_islocal()) {
 *   inv = ~data_0219ee08; if ((inv & arg) == inv) r = 1; } return r. */
extern int data_0219ee08;
extern int ip_islocal(int ip);

int is_broadcast(int address) {
    int r = 0;

    if (ip_islocal(address) != 0) {
        int inv = ~data_0219ee08;

        if ((inv & address) == inv) {
            r = 1;
        }
    }
    return r;
}
