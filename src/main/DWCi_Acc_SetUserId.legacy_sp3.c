/* DWCi_Acc_SetUserId: store a 43-bit id in the node. The high 11 bits go into the
 * low field of the flag word, the low 32 bits into the second word.
 * Counterpart of the getter DWCi_Acc_GetUserId. */
typedef struct {
    int flags;
    int idLow;
} Node;

extern int DWCi_Acc_SetMaskBits(int *word, int value, int shift, int mask);

void DWCi_Acc_SetUserId(Node *node, unsigned long long id) {
    DWCi_Acc_SetMaskBits(&node->flags, (int)(id >> 32), 0, 0x7ff);
    node->idLow = (int)id;
}
