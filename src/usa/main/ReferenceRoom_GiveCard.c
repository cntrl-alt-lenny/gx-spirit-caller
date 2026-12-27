/* The six reward flags select a card. Keep the order of the branches for the match. */
extern void *SysWork_GetStoryEvent(void);
extern void Card_GiveWithData(int card, int count);

int ReferenceRoom_GiveCard(int flag) {
    int card;
    void *ctx;

    card = 0;
    if (flag > 0x20000) {
        goto gt_20000;
    }
    if (flag >= 0x20000) {
        goto eq_20000;
    }
    if (flag > 0x8000) {
        goto gt_8000;
    }
    if (flag == 0x8000) {
        card = 0x161d;
    }
    goto tail;

gt_8000:
    if (flag == 0x10000) {
        card = 0x154c;
    }
    goto tail;

gt_20000:
    if (flag > 0x80000) {
        goto gt_80000;
    }
    if (flag >= 0x80000) {
        goto eq_80000;
    }
    if (flag == 0x40000) {
        card = 0x119b;
    }
    goto tail;

gt_80000:
    if (flag == 0x100000) {
        card = 0x18f6;
    }
    goto tail;

eq_20000:
    card = 0x132f;
    goto tail;

eq_80000:
    card = 0x1798;
tail:

    ctx = SysWork_GetStoryEvent();
    *(unsigned int *)((char *)ctx + 0x18) =
        (*(unsigned int *)((char *)ctx + 0x18) & 0xffff0000) | (card & 0xffff);
    Card_GiveWithData(card, 1);
    return card;
}
