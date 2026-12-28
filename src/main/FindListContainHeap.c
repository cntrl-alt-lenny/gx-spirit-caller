extern char gRootHeapList[];
extern char *FindContainHeap(char *node, void *key);

char *FindListContainHeap(void *key) {
    char *root = gRootHeapList;
    char *r;

    r = FindContainHeap(root, key);
    if (r != 0) {
        root = r + 0xc;
    }
    return root;
}
