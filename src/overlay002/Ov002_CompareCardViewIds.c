int Ov002_CompareCardViewIds(const void *left, const void *right) {
    const short *leftId = left;
    const short *rightId = right;

    return *leftId - *rightId;
}
