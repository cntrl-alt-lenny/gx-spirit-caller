#ifndef GAME_SECURE_SESSION_H_
#define GAME_SECURE_SESSION_H_

#include "../game/cps.h"

/* Read and write records and handle secure connection setup. */

extern void CPS_SslAddRandomSeed(void *data, int size);
extern void CPSi_SslCleanup(void);
extern void CPSi_SslClose(CpsSocket *socket);
extern void CPSi_SslConsume(unsigned int n, CpsSocket *socket);
extern int CPSi_SslGetLength(CpsSocket *connection);
extern void CPSi_SslListen(CpsSocket *socket);
extern void CPSi_SslPeriodical(int now);
extern int CPSi_SslWrite2(u8 *a, u32 n, u8 *b, int m, CpsSocket *conn);
extern u32 auth_cert(CpsSsl *ssl);
extern void cache_session(CpsSsl *g, unsigned int key, unsigned int port);
extern int cert_item(CpsSsl *ssl, u8 **pp, int depth, int index, int mode);
extern int cert_item_len(unsigned char **pp);
extern void client_hello(CpsSsl *ssl, u8 *p);
extern void client_hello_v2(CpsSsl *ssl, u8 *p);
extern int compare_fqdn(char *str, char *pattern);
extern void create_master_secret(CpsSsl *ssl);
extern void create_ms_sub(void *output, char *label, char *context);
extern int decrypt(CpsSsl *ssl, u8 *data, int length);
extern void decrypt_premaster_secret(unsigned char *out, unsigned char *in, CpsSslPrivateKey *key);
extern CpsSslPublicKey *get_rootCA(CpsSsl *c, const char *key);
extern unsigned int get_seqno(void);
extern int has_method(unsigned char *p, int count, int stride, int target);
extern void purge_session(CpsSsl *ssl);
extern int ssl_connect_try(CpsSocket *socket);
extern int ssl_listen_try(CpsSocket *socket);
extern void ssl_sha1_char_from_long(void *a, void *b, int n);
extern void try_fill_record(CpsSocket *socket);
extern int validate_signature(CpsSsl *ssl, CpsSslPublicKey *key);
extern int version_ok(int x, int unused1);

#endif /* GAME_SECURE_SESSION_H_ */
