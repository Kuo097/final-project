#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "store.h"
#define M 150
#define N 35

void cart(Store *store) {
    char cid[N];
    scanf("%s", cid);
    Carts *cart = calloc(1, sizeof(Carts));//if cart repeat?
    if (cart == NULL) return;
    strcpy(cart->cid, cid);
    cart->next = store->first_cart;
    store->first_cart = cart;
    printf("OK CART %s\n", cid);
}

void insert_item(CartItem **head, CartItem *newItem) {
    CartItem **pp = head;
    while (*pp != NULL && strcmp((*pp)->pid, newItem->pid) < 0)
        pp = &(*pp)->next;
    newItem->next = *pp;
    *pp = newItem;
}

Carts *findcart(Carts *curCart, char cid[]) {
    while (curCart != NULL && strcmp(curCart->cid, cid) != 0)
        curCart = curCart->next;
    return curCart;
}

void add(Store *store) {
    char cid[N], pid[N];
    int n;
    Product *Prod = store->first_prod;
    if (scanf("%s%s%d", cid, pid, &n) != 3) return;
    Carts *curCart = findcart(store->first_cart, cid);

    if (curCart == NULL) {
        printf("ERR NO_CART\n");
        return;
    }

    CartItem *curItem = curCart->first_item;
    while (curItem != NULL && strcmp(curItem->pid, pid) != 0)
        curItem = curItem->next;

    if (curItem == NULL) {
        curItem = calloc(1, sizeof(CartItem));//qty = 0
        if (curItem == NULL) return;
        //check pid
        while (Prod != NULL && strcmp(Prod->pid, pid) != 0)
            Prod = Prod->next_prod;
        if (Prod == NULL) {
            printf("ERR NO_PRODUCT\n");
            free(curItem);
            return;
        }
        strcpy(curItem->pid, pid);
        insert_item(&curCart->first_item, curItem);
        curItem->p = 100;
    }
    curItem->qty += n;
    printf("OK ADD %s %s %d\n", cid, pid, curItem->qty);
}

void close_cart(Store *store, Carts *tarCart) {
    if (tarCart == store->first_cart) {
        store->first_cart = tarCart->next;
        
        CartItem *curItem = tarCart->first_item;
        while (curItem != NULL) {
            CartItem *nextItem = curItem->next;
            free(curItem);
            curItem = nextItem;
        }
        free(tarCart);
    }
    else {
        Carts *preCart = store->first_cart;
        while (preCart != NULL) {
            if (preCart->next == tarCart) break;
            preCart = preCart->next;
        }
        preCart->next = tarCart->next;

        CartItem *curItem = tarCart->first_item;
        while (curItem != NULL) {
            CartItem *nextItem = curItem->next;
            free(curItem);
            curItem = nextItem;
        }
        free(tarCart);
    }
}

bool check(Store *store, Carts *curCart) {
    if (curCart == NULL) {
        printf("ERR NO_CART\n");
        return false;
    }
    CartItem *curItem = curCart->first_item;
    Product *curProd = store->first_prod;

    while (curItem != NULL) {
        curProd = store->first_prod;
        while (curProd != NULL && strcmp(curProd->pid, curItem->pid) != 0) {
            curProd = curProd->next_prod;
        }
        if (curProd->price == -1) {
            printf("ERR NO_PRICE\n");
            close_cart(store, curCart);
            return false;
        }
        if (curProd->qty < curItem->qty) {
            printf("ERR INSUFFICIENT %s\n", curProd->pid);
            close_cart(store, curCart);
            return false;
        }
        curItem = curItem->next;
    }
    return true;
}

void set_promo(Store *store, Carts *curCart) {
    CartItem *curItem = curCart->first_item, *curItem2 = curCart->first_item;;
    Promo *pro = store->promo;
    while (curItem != NULL && strcmp(curItem->pid, pro->pidA)) {
        curItem = curItem->next;
    }
    if (curItem->qty >= pro->n) {
        while (curItem2 != NULL && strcmp(curItem2->pid, pro->pidB)) {
            curItem2 = curItem2->next;
        }
        curItem2->p = pro->p;
    }
}

int choose_gift(Store *store, Carts *curCart) {//return short cnt
    if (store->first_prod != NULL) {
        Product *curProd = store->first_prod;
        while (curProd != NULL) {
            if (curProd->price != -1 && curProd->qty > 0) break;
            curProd = curProd->next_prod;
        }
        if (curProd == NULL) return 1;//gift_short++;
        int x = curProd->price - curProd->head->cost;
        Product *giftProd = curProd;
        while (curProd != NULL) {
            if (curProd->price == -1 || curProd->qty == 0);
            else if (curProd->price - curProd->head->cost < x) {
                x = curProd->price - curProd->head->cost;
                giftProd = curProd;
            }
            curProd = curProd->next_prod;
        }
        Batch *curBatch = giftProd->head;
        printf("GIFT %s @%d\n", giftProd->pid, curBatch->cost);
        curCart->giftcost += curBatch->cost;
        store->giftcost += curBatch->cost;
        giftProd->value -= curBatch->cost;
        giftProd->qty--;
        curBatch->qty--;
        if (curBatch->qty == 0) {
            giftProd->head = curBatch->next_batch;
            store->batch_cnt--;
            free(curBatch);
        }
        return 0;
    }
    else return 1;
}

void checkout(Store *store) {
    char cid[N];
    if (scanf("%s", cid) != 1) return;
    Carts *curCart = findcart(store->first_cart, cid);

    if (!check(store, curCart)) {//check price and stock
        return;
    }
    CartItem *curItem = curCart->first_item;
    Product *curProd = store->first_prod;
    printf("RECEIPT %s\n", cid);
    if (store->promo != NULL) set_promo(store, curCart);
    while (curItem != NULL){
        curProd = store->first_prod;
        while (curProd != NULL && strcmp(curProd->pid, curItem->pid) != 0) {
            curProd = curProd->next_prod;
        }
        int qty = curItem->qty;
        while (qty > 0) {
            Batch *curBatch = curProd->head;
            if (curBatch->qty - qty >= 0) {
                curProd->value -= curBatch->cost * qty;//report() to recompute? or seperate?
                curProd->qty -= qty;
                curBatch->qty -= qty;
                curItem->subtotal += curProd->price * qty;
                curCart->cost += curBatch->cost * qty;
                printf("  %s x%d @%d ", curProd->pid, curItem->qty, curProd->price);
                curItem->subtotal = ((curItem->subtotal * curItem->p + 50) / 100);
                if (curItem->p < 100) printf("*%d%% ", curItem->p);
                printf("= %d\n", curItem->subtotal);
                curCart->total += curItem->subtotal;
                qty = 0;
            }
            else {
                qty -= curBatch->qty;
                curItem->subtotal += curProd->price * curBatch->qty;
                curCart->cost += curBatch->cost * curBatch->qty;
                curProd->value -= curBatch->cost * curBatch->qty;
                curProd->qty -= curBatch->qty;
                curBatch->qty = 0;
            }
            if (curBatch->qty == 0) {
                curProd->head = curBatch->next_batch;
                store->batch_cnt--;
                free(curBatch);
            }
        }
        curItem = curItem->next;
    }
    
    store->revenue += curCart->total;
    store->cogs += curCart->cost;
    printf("TOTAL %d\n", curCart->total);
    printf("COST %d\n", curCart->cost);
    int short_cnt = 0;
    if (curCart->total >= 1000) {
        int x = curCart->total;
        while (x >= 1000) {
            short_cnt += choose_gift(store, curCart);
            x -= 1000;
        }
    }
    else printf("GIFT none\n");
    if (short_cnt > 0) printf("GIFT_SHORT %d\n", short_cnt);
    printf("PROFIT %d\n", curCart->total - curCart->cost - curCart->giftcost);//- giftcost
    close_cart(store, curCart);
}