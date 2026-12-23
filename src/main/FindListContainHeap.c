extern char data_021a08d4[];
extern char *FindContainHeap(char *root, int key);

char *FindListContainHeap(int key)
{
    char *root = data_021a08d4;
    char *r;

    r = FindContainHeap(root, key);
    if (r != 0)
        root = r + 0xc;
    return root;
}
