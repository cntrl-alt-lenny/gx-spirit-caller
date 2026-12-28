extern int get_targetip(int address);
extern void *inq_arpcache(int address);

int no_need_inq(int address) {
    int ip = get_targetip(address);

    if (!ip) {
        return 1;
    }
    return (int)inq_arpcache(ip);
}
