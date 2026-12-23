/* FS_ReadFile: thunk — `FSi_ReadFileCore` with r3 = mov #0x0. */

typedef struct Node Node;

extern int FSi_ReadFileCore(Node *self, int buffer, int size, int async);

int FS_ReadFile(void *file, void *dst, int length) {
    return FSi_ReadFileCore(file, (int)dst, length, 0);
}
