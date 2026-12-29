#ifndef GAME_GS_REGISTRATION_H_
#define GAME_GS_REGISTRATION_H_

/* Bytes 13 to 20 are echoed unchanged. The cookie is in network order. */
typedef struct {
    unsigned char marker[6];
    unsigned char version, type;
    unsigned char cookie[4];
    unsigned char index;
    unsigned char tail[8];
} RegistrationHeader;

#endif
