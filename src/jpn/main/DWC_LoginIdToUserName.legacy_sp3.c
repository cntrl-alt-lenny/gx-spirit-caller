/* DWC_LoginIdToUserName: DWCi_Acc_LoginIdToUserName with the number the context keeps at 0x24. */
typedef struct {
    char pad0[0x24];
    unsigned int unk24;
} Context;

extern void DWCi_Acc_LoginIdToUserName(void *entry, unsigned int number, char *out);

void DWC_LoginIdToUserName(Context *context, void *entry, char *out) {
    DWCi_Acc_LoginIdToUserName(entry, context->unk24, out);
}
