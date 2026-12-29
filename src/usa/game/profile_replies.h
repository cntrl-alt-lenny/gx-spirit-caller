#ifndef GAME_PROFILE_REPLIES_H_
#define GAME_PROFILE_REPLIES_H_

#include "../game/buddy_service.h"

typedef struct {
    int profileId;
    int date;
    char *text;
} GpTextReply;

typedef struct {
    int result;
    char email[GP_EMAIL_SIZE];
    int count;
    char **nicks;
    char **uniqueNicks;
} GpNicksReply;

typedef struct {
    int profileId;
    char nick[GP_NICK_SIZE];
    int statusCode;
    char status[GP_STATUS_SIZE];
} GpProductPlayer;

typedef struct {
    int result;
    int productId;
    int count;
    GpProductPlayer *players;
} GpProductPlayersReply;

typedef struct {
    int result;
    int count;
    GpProfileMatch *profiles;
} GpOthersReply;

typedef struct {
    int result;
    int numSuggestedNicks;
    char **suggestedNicks;
} GpUniqueNicksReply;

typedef struct {
    char *nick;
    char *email;
    GpProfile **out;
    int isFound;
} GpNickSearch;

#endif /* GAME_PROFILE_REPLIES_H_ */
