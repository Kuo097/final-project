#ifndef __STORE_H__
#define __STORE_H__
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct batch {
    int batch_id, cost, qty;
    struct batch *next;
}Batch;

typedef struct product {
    char pid[20], name[40];
    int qty, price, value;
    struct product *next;
    Batch *head_batch;
    Batch *tail_batch;
}Product;

typedef struct cart_item {
    char pid[20];
    int qty, subtotal, p;
    struct cart_item *next;
} CartItem;

typedef struct cart {
    char cid[20];
    int total, cost, giftcost;
    CartItem *first_item;
    struct cart *next;
}Carts;

typedef struct promo{
    char pidA[20], pidB[20];
    int n, p;
}Promo;

typedef struct store {
    int SKU_cnt, cart_cnt, batch_cnt, next_batch_id;
    int revenue, cogs, giftcost;
    Product *first_prod, *last_prod;
    Carts *first_cart;
    Promo *promo;
}Store;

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
void close_cart(Store*, Carts*);
bool check(Store*, Carts*);
void set_promo(Store*, Carts*);
void del_batch(Store*, Product*, Batch*);
int choose_gift(Store*, Carts*);
void checkout(Store*);
void save(FILE*, Store*);
void load(FILE*, Store*);
void quit();
void del_cart(Carts*);
void freeAll(Store*);

#endif