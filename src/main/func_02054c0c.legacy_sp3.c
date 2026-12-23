extern int SOC_InetAtoN(int a, int *out);

int func_02054c0c(int a) {
    int out;
    if (SOC_InetAtoN(a, &out) == 0) {
        return -1;
    }
    return out;
}
