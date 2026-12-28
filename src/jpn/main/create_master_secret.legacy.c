/* Replaces the premaster secret by the master secret: three MD5 results, each with its own label. */
#include "../game/cps.h"

extern void create_ms_sub(void *output, char *label, char *ssl);

extern char gSslMasterSecretLabelA[];
extern char gSslMasterSecretLabel2[];
extern char gSslMasterSecretLabelCcc[];

void create_master_secret(CpsSsl *ssl) {
    char buf[CPS_SSL_SECRET_SIZE];

    create_ms_sub(buf + 0 * CPS_MD5_SIZE, gSslMasterSecretLabelA, (char *)ssl);
    create_ms_sub(buf + 1 * CPS_MD5_SIZE, gSslMasterSecretLabel2, (char *)ssl);
    create_ms_sub(buf + 2 * CPS_MD5_SIZE, gSslMasterSecretLabelCcc, (char *)ssl);

    func_02094688(buf, ssl->masterSecret, CPS_SSL_SECRET_SIZE);
}
