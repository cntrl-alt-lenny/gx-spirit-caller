#include "../game/datagrams.h"

/* Starts a packet: the tag and the 4 bytes of the id. The volatile reads keep the order in which the
 * original loads the bytes. */
void GsReport_InitPacketHeader(GsReportBuffer *buffer, int tag, const unsigned char *id) {
    unsigned char *p = (unsigned char *)&buffer->data[1];
    unsigned char b0, b1, b2, b3;

    buffer->data[0] = tag;
    b0 = *(volatile unsigned char *)&id[0];
    b1 = id[1];
    p[0] = b0;
    p[1] = b1;
    b2 = *(volatile unsigned char *)&id[2];
    b3 = id[3];
    p[2] = b2;
    p[3] = b3;
    buffer->len = 5;
}
