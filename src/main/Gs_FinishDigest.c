/* Gs_FinishDigest: minimal pass-through thunk to DGT_Hash1GetDigest_R. */

extern void DGT_Hash1GetDigest_R(void *out, void *ctx);

void Gs_FinishDigest(void *p, void *arg1) {
    DGT_Hash1GetDigest_R(p, arg1);
}
