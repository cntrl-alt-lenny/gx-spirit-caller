extern int SOC_Fcntl(void *self, int action, int flags);

int func_02055250(void *self, int flag) {
    int cur = SOC_Fcntl(self, 3, 0);
    int newval = flag ? (cur & ~4) : (cur | 4);
    return SOC_Fcntl(self, 4, newval) == 0;
}
