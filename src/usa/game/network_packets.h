#ifndef GAME_NETWORK_PACKETS_H_
#define GAME_NETWORK_PACKETS_H_

#include "../game/cps.h"

/* Dispatch network packets and handle connection state and address assignment. */

extern int CPSi_SocWrite2(u8 *first, int firstSize, u8 *second, int secondSize);
extern void CPSi_TcpListenRaw(CpsSocket *self);
extern u8 *check_frag(u8 *packet, int *complete);
extern CpsSocket *check_listener(CpsIpHeader *header, CpsTcpHeader *packet);
extern int check_socket(CpsIpHeader *header, CpsTcpHeader *packet, CpsSocket *socket);
extern int check_tcpudpsum(void *packet, unsigned int size, unsigned char *header,
    unsigned int protocol);
extern void dispatch_arp(CpsArpPacket *packet, unsigned int size);
extern void dispatch_icmp(CpsIpHeader *header, u8 *packet, int size);
extern void dispatch_tcp(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern void dispatch_udp(CpsIpHeader *header, CpsUdpHeader *packet, unsigned int size);
extern void dt_ack(CpsIpHeader *header, CpsTcpHeader *packet, unsigned int size);
extern void dt_fin(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern void dt_rst(CpsIpHeader *header, CpsTcpHeader *packet);
extern void dt_syn(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern void dt_syn_LISTEN(CpsIpHeader *header, CpsTcpHeader *packet, CpsSocket *socket);
extern void dt_synack(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern void find_session_from_IP(CpsSsl *ssl, u32 address, int port);
extern void find_session_from_id(CpsSsl *ssl);
extern int find_specific_socket(CpsIpHeader *header, CpsTcpHeader *packet, int size);
extern int ip_islocal(unsigned int ip);
extern int ip_isme(int address);
extern int is_broadcast(int address);
extern int maccmp(const unsigned short *left, const unsigned short *right);
extern void make_dn(char *dst, char *src, int n);
extern void process_icmp_reply(CpsIpHeader *header, CpsIcmpHeader *packet, unsigned int size);
extern void rcv_certificate(CpsSsl *ssl, u8 *p);
extern void rcv_client_key_exchange(CpsSsl *ssl, u8 *secret);
extern int rcv_finished(CpsSsl *ssl, u8 *digests);
extern void rcv_server_hello(CpsSsl *ssl, u8 *p);
extern void reply_arp(CpsArpPacket *packet);
extern void reply_icmp(CpsIpHeader *header, CpsIcmpHeader *packet, int length);
extern void reset_network_vars(int networkState);
extern void send_client_hello(CpsSocket *socket);
extern void send_client_key_exchange(CpsSocket *socket);
extern void send_ether(u8 *packet, int headerSize, u8 *data, int size, u32 address, u16 type);
extern void send_ip_frag(void *header, u32 prefix, void *data, u32 length, u32 address,
    u32 fragment);
extern void send_ping(u8 *data, int size, CpsSocket *socket);
extern int send_server_hello(CpsSocket *socket);
extern void send_udp(u8 *data, u32 size, CpsSocket *socket);
extern void set_random(unsigned char *dst, int len);
extern int tcp_write_do(u8 *data, u32 remaining, CpsSocket *socket, int single);
extern int tcp_write_do2(u8 *first, u32 firstSize, u8 *second, int secondSize, CpsSocket *socket,
    int single);
extern void throw_packet(void);
extern int valid_IP(int source, int destination);

#endif /* GAME_NETWORK_PACKETS_H_ */
