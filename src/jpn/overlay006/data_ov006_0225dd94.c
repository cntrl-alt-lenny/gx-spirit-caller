typedef struct {
    int f0;                       /* +0x00: confirmed int (sinit ctor/dtor target; __register_global_object-registered) */
    unsigned char pad_04[0x34];    /* +0x04..+0x37: unconfirmed by any traced consumer */
    int f38;                      /* +0x38: confirmed int (func_ov006_021c6d34.c) */
    unsigned char pad_3c[0x10];    
    int f4c;                      /* +0x4c: confirmed int, dedicated setter func_ov006_021c6e70.c */
    int f50;                      /* +0x50: confirmed int, dedicated setter func_ov006_021c6e7c.c */
    int f54;                      /* +0x54: confirmed int, dedicated setter func_ov006_021c6e88.c */
    unsigned char text_58[0x20];   /* +0x58..+0x77: format/text buffer, presence confirmed (func_ov006_021c6d34.c via func_020a9698), exact width/content unconfirmed */
} Ov006Obj6d8c;

Ov006Obj6d8c data_ov006_0225dd94;
