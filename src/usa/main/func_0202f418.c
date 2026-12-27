/* func_0202f418 — range jump-table membership + two singleton compares */
int func_0202f418(int card) {
    switch (card) {
    case 0x1a90:
    case 0x1a91:
    case 0x1a92:
    case 0x1a93:
    case 0x1a94:
    case 0x1a95:
    case 0x1af1:
    case 0x1b4b:
        return 1;
    }
    return 0;
}
