/* Ov007_GetAttackSound: 2D global-table lookup (row stride 0x20, col stride 0x4).
 *
 * Reads `data_ov007_021b2fc0[idx1].col[idx2]` where each "row" is
 * an 0x20-byte struct interpreted as int[8]. Sibling of
 * ov007_021b2be8.c (same table family, different base offset +4
 * into the row).
 */

extern char data_ov007_021b2fc0[];

int Ov007_GetAttackSound(int _ctx, int idx1, int idx2) {
    int *row = (int *)(data_ov007_021b2fc0 + idx1 * 0x20);
    (void)_ctx;
    return row[idx2];
}
