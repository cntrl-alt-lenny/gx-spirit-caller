/* Card_IsInCard6826Group — small contiguous-range membership via addls jump-table */
int Card_IsInCard6826Group(int card) {
    switch (card) {
    case 0x1aaa:
    case 0x1aab:
    case 0x1aac:
    case 0x1aad:
        return 1;
    }
    return 0;
}
