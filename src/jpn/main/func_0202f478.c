/* func_0202f478 — small contiguous-range membership via addls jump-table */
int func_0202f478(int card) {
    switch (card) {
    case 0x1aaa:
    case 0x1aab:
    case 0x1aac:
    case 0x1aad:
        return 1;
    }
    return 0;
}
