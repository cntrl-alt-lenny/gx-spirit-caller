typedef struct {
    int *offsets;
    char *base;
} Table_021e7f04;

char *func_ov004_021e7f04(Table_021e7f04 *table, unsigned int index)
{
    return table->base + table->offsets[index & 0xffff];
}
