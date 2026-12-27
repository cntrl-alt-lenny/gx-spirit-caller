extern void NNSi_G2dUnpackUserExCellAttrBank(void *p);

void UnPackExtendedData_(void *p) {
    NNSi_G2dUnpackUserExCellAttrBank((char *)p + 0x8);
}
