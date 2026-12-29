/* Sends ChangeCipherSpec and our encrypted Finished message. The handshake digests are saved in
 * the work contexts around their use and put back. */
#include <nitro/mi.h>

#include "../game/cps.h"

void send_change_cipher_spec_and_finished(CpsSocket *socket) {
    CpsSsl *ssl = socket->ssl;
    u8 *buf = gCpsAlloc(0x83);
    int length;

    if (buf == NULL) {
        ssl->state = CPS_SSL_FAILED;
        return;
    }

    /* the ChangeCipherSpec record */
    buf[0] = SSL_CHANGE_CIPHER_SPEC;
    buf[1] = 3;
    buf[2] = 0;
    buf[3] = 0;
    buf[4] = 1;
    buf[5] = 1;
    MI_CpuFill8(ssl->writeSequence, 0, sizeof(ssl->writeSequence));

    /* the handshake record with Finished: an MD5 and a SHA-1 digest, 36 bytes */
    buf[6] = SSL_HANDSHAKE;
    buf[7] = 3;
    buf[8] = 0;
    buf[9] = 0;
    buf[0xa] = 0x28;
    buf[0xb] = SSL_FINISHED;
    buf[0xc] = 0;
    buf[0xd] = 0;
    buf[0xe] = CPS_MD5_SIZE + CPS_SHA1_SIZE;
    MI_CpuCopyBytes(&ssl->handshakeMd5, &ssl->md5, sizeof(CpsMd5));

    finished_md5((char *)ssl, (char *)buf + 0xf, 0);
    MI_CpuCopyBytes(&ssl->md5, &ssl->handshakeMd5, sizeof(CpsMd5));
    MI_CpuCopyBytes(&ssl->handshakeSha1, &ssl->sha1, sizeof(CpsSha1));

    finished_sha1(ssl, buf + 0x1f, 0);
    MI_CpuCopyBytes(&ssl->sha1, &ssl->handshakeSha1, sizeof(CpsSha1));

    update_digest((char *)ssl, buf + 0xb, 0x28);

    length = make_ciphertext(ssl, buf + 6);
    CPSi_TcpWrite2Raw(buf, length + 6, NULL, 0, socket);

    gCpsFree(buf);
}
