#ifndef GAME_DESTRUCTOR_H_
#define GAME_DESTRUCTOR_H_

typedef struct dtor_node {
    struct dtor_node *next;
    void (*dtor)(void *obj);
    void *obj;
} DestructorNode;

extern DestructorNode *gGlobalDestructorChain;

#endif
