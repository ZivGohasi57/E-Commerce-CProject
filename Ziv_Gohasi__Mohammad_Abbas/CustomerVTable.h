#ifndef CUSTOMERVTABLE_H
#define CUSTOMERVTABLE_H

struct _Customer;

typedef struct {

    void (*print)(const struct _Customer* data);
    void (*free)(struct _Customer* data);

} CustomerVTable;
#endif