/* gCpsCertOids (24 bytes = 6 pointers). */

extern char gCpsCertOidSlot0;
extern char gCpsCertOidKey1;
extern char gCpsOidPublicKey2;
extern char gCpsMd5SignatureOid;
extern char gCpsOidSha1Signature;
extern char gCpsCertOidCommonName;

void *gCpsCertOids[6] = {
    &gCpsCertOidSlot0,
    &gCpsCertOidKey1,
    &gCpsOidPublicKey2,
    &gCpsMd5SignatureOid,
    &gCpsOidSha1Signature,
    &gCpsCertOidCommonName,
};
