extern int data_0219ee18;
extern int ip_islocal(int ip);

int get_targetip(int address) {
    if (ip_islocal(address)) {
        return address;
    }
    return data_0219ee18;
}
