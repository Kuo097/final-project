#ifndef __STORE_H__
#define __STORE_H__
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct batch {
    int batch_id, cost, qty;
    struct batch *next_batch;
}Batch;

typedef struct product {
    char pid[16], name[32];
    int qty, price, value;
    struct product *next_product;
    Batch *head;
    Batch *tail;
}Product;

typedef struct cart_item {
    char pid[16];
    int qty, subtotal, p;
    struct cart_item *next;
} CartItem;

typedef struct cart {
    char cid[16];
    int total, cost, giftcost;
    CartItem *first_item;
    struct cart *next;
}Carts;

typedef struct promo{
    char pidA[16], pidB[16];
    int n, p;
}Promo;

typedef struct store {
    int SKU_cnt, cart_cnt, next_batch_id;
    int revenue, cogs, giftcost;
    Product *first_product;
    Carts *first_cart;
    Promo *promo;
}Store;

void init(Store*);
bool cmp(const char*, const char*);
void insert_prod(Product**, Product*);
void add_batch(Product*, Batch*);
void import(FILE*, Store*);
void query(Store*);
void price(Store*);
void report(Store*);
void cart(Store*);
Carts *findcart(Carts*, char[]);
void add(Store*);
bool check(Store*, Carts*);
void set_promo(Store*, Carts*);
int choose_gift(Store*, Carts*);
void checkout(Store*);
void build();
void quit();
void freeAll(Store*);

#endif