#ifndef GAME_PACKET_QUEUE_HEADER_H_
#define GAME_PACKET_QUEUE_HEADER_H_

typedef struct {
    unsigned char type, wrap;
    unsigned short length;
} PacketHeader;

#endif /* GAME_PACKET_QUEUE_HEADER_H_ */
