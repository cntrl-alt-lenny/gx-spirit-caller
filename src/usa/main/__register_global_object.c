struct dtor_node {
    struct dtor_node *next;
    void (*dtor)(void *obj);
    void *obj;
};

extern struct dtor_node *gGlobalDestructorChain;

void __register_global_object(void *obj, void (*dtor)(void *obj), void *chain_slot) {
    struct dtor_node *node = (struct dtor_node *)chain_slot;
    node->next = gGlobalDestructorChain;
    node->dtor = dtor;
    node->obj = obj;
    gGlobalDestructorChain = node;
}
