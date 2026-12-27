extern int data_0219e4d0;

int Gs_CheckSocketResult(int result, int fallback) {
    if (result < 0) {
        data_0219e4d0 = result;
        result = fallback;
    }
    return result;
}
