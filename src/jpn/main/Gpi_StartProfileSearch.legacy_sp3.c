#include "../game/buddy_service.h"

extern char gGpiNoSearchCriteriaError[];

int Gpi_StartProfileSearch(GpConnection **connection, char *nick, char *uniqueNick, char *email,
                           char *firstName, char *lastName, int icquin, int skip, int wait,
                           GpCallbackFunction callback, void *user) {
    GpSearch *search;
    int result;

    if ((nick == 0 || *nick == 0) && (email == 0 || *email == 0) &&
        (firstName == 0 || *firstName == 0) && (lastName == 0 || *lastName == 0) && icquin == 0 &&
        (uniqueNick == 0 || *uniqueNick == 0)) {
        Gpi_SetErrorString(connection, gGpiNoSearchCriteriaError);
        return GP_INVALID_CALL;
    }
    result = Gpi_AllocateSearchData(connection, &search, SEARCH_PROFILES);
    if (result != 0) {
        return result;
    }
    if (nick == 0) {
        search->nick[0] = 0;
    } else {
        Gpi_CopyString(search->nick, nick, GP_NICK_SIZE);
    }
    if (uniqueNick == 0) {
        search->uniqueNick[0] = 0;
    } else {
        Gpi_CopyString(search->uniqueNick, uniqueNick, GP_UNIQUE_NICK_SIZE);
    }
    if (email == 0) {
        search->email[0] = 0;
    } else {
        Gpi_CopyString(search->email, email, GP_EMAIL_SIZE);
    }
    Gs_LowercaseString(search->email);
    if (firstName == 0) {
        search->firstName[0] = 0;
    } else {
        Gpi_CopyString(search->firstName, firstName, GP_FIRST_NAME_SIZE);
    }
    if (lastName == 0) {
        search->lastName[0] = 0;
    } else {
        Gpi_CopyString(search->lastName, lastName, GP_LAST_NAME_SIZE);
    }
    search->icquin = icquin;
    if (skip < 0) {
        skip = 0;
    }
    search->skip = skip;
    result = Gpi_StartSearchOperation(connection, search, wait, callback, user);
    if (result != 0) {
        return result;
    }
    return GP_NO_ERROR;
}
