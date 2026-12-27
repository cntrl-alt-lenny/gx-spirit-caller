/* Only adjacent entries are compared. After a removal, test the new neighbour too. */
extern void func_02094688(const void *src, void *dst, unsigned int size);

unsigned short Array_RemoveDuplicates(char *base, unsigned short count, int size,
    int (*compare)(const void *, const void *)) {
    int j;
    int i;

    for (i = 0; i < count - 1;) {
        int offset = size * i;

        if (compare(base + i * size, base + (offset + size)) == 0) {
            for (j = i + 1; j < count - 1; j++) {
                int srcOffset = size * j;

                func_02094688(base + (srcOffset + size), base + j * size, size);
            }
            count--;
        } else {
            i++;
        }
    }
    return count;
}
