/* Ov002_GetSlotDefense: twin of `_021c8470` — same callee, reads
 * buf[+0x18]. sp3.
 */

extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);

int Ov002_GetSlotDefense(int a, int b) {
    int buf[11];
    Ov002_ComputeCardStats(a, b, buf);
    return buf[6];
}
