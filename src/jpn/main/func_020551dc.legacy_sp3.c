extern int SOC_Fcntl(void *self, int action, int flags);

int func_020551dc(void *self, int flag) {
    int cur = SOC_Fcntl(self, 3, 0);
    int newval = flag ? (cur & ~4) : (cur | 4);
    return SOC_Fcntl(self, 4, newval) == 0;
}
