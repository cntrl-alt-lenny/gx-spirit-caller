#include "../game/buddy_service.h"

void Gpi_CopyProfileInfo(GpProfileInfo *info, GpProfileReply *reply) {
    if (info->nick == 0) {
        reply->nick[0] = 0;
    } else {
        Gpi_CopyString(reply->nick, info->nick, sizeof(reply->nick));
    }
    if (info->uniqueNick == 0) {
        reply->uniqueNick[0] = 0;
    } else {
        Gpi_CopyString(reply->uniqueNick, info->uniqueNick, sizeof(reply->uniqueNick));
    }
    if (info->email == 0) {
        reply->email[0] = 0;
    } else {
        Gpi_CopyString(reply->email, info->email, sizeof(reply->email));
    }
    if (info->firstName == 0) {
        reply->firstName[0] = 0;
    } else {
        Gpi_CopyString(reply->firstName, info->firstName, sizeof(reply->firstName));
    }
    if (info->lastName == 0) {
        reply->lastName[0] = 0;
    } else {
        Gpi_CopyString(reply->lastName, info->lastName, sizeof(reply->lastName));
    }
    if (info->homepage == 0) {
        reply->homepage[0] = 0;
    } else {
        Gpi_CopyString(reply->homepage, info->homepage, sizeof(reply->homepage));
    }
    reply->icquin = info->icquin;
    Gpi_CopyString(reply->zipCode, info->zipCode, sizeof(reply->zipCode));
    Gpi_CopyString(reply->countryCode, info->countryCode, sizeof(reply->countryCode));
    reply->longitude = info->longitude;
    reply->latitude = info->latitude;
    /* place is inline, but copying it unconditionally drops three original instructions. */
    if (info->place == 0) {
        reply->place[0] = 0;
    } else {
        Gpi_CopyString(reply->place, info->place, sizeof(reply->place));
    }
    reply->birthDay = info->birthDay;
    reply->birthMonth = info->birthMonth;
    reply->birthYear = info->birthYear;
    reply->sex = info->sex;
    reply->pmask = info->pmask;
    if (info->aim == 0) {
        reply->aim[0] = 0;
    } else {
        Gpi_CopyString(reply->aim, info->aim, sizeof(reply->aim));
    }
    /* The repeated assignments after copying aim are present in the original. */
    reply->icquin = info->icquin;
    reply->longitude = info->longitude;
    reply->latitude = info->latitude;
    reply->birthDay = info->birthDay;
    reply->birthMonth = info->birthMonth;
    reply->birthYear = info->birthYear;
    reply->sex = info->sex;
    reply->pmask = info->pmask;
    reply->pic = info->pic;
    reply->occ = info->occ;
    reply->ind = info->ind;
    reply->inc = info->inc;
    reply->mar = info->mar;
    reply->chc = info->chc;
    reply->i1 = info->i1;
    reply->o1 = info->o1;
    reply->conn = info->conn;
}
