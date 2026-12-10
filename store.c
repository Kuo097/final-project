#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "store.h"
#define M 150
#define N 35

void init(Store *store) {//no need
    store->next_batch_id = 1;
    store->SKU_cnt = 0;
    store->cart_cnt = 0;
    store->first_product = NULL;
    store->first_cart = NULL;
}

bool cmp(const char *s1, const char *s2) {
    if (strcmp(s1, s2) == 0)
        return true;
    else
        return false;
}
//---for import()--------------------------------------------------
/* bool inlist(Product *firstProd, char pid[]) {
    Product *curProd = firstProd;
    while (curProd != NULL) {
        if (cmp(pid, curProd->pid)) return true;
        curProd = curProd->next_product;
    }
    return false;
} */

void insert_prod(Product **head, Product *newProd) {
    Product **pp = head;
    while (*pp != NULL && strcmp((*pp)->pid, newProd->pid) < 0) {
        pp = &(*pp)->next_product;
    }
    newProd->next_product = *pp;
    *pp = newProd;
}//why need double pointer cause transfer

void add_batch(Product *curProd, Batch *newBatch) {//add to tail
    if (curProd->tail == NULL) curProd->head = newBatch;
    else curProd->tail->next_batch = newBatch;
    curProd->tail = newBatch;
    curProd->qty += newBatch->qty;
    curProd->value += newBatch->qty * newBatch->cost;
}

//-----------------------------------------------------------------
void import(FILE *fr, Store *store) {
    int cnt = 0;
    char line[M], temp[M];
    Product *Prod, *tempProd;
    Batch *newBatch;
    while (fgets(line, M, fr) != NULL) {
        newBatch = calloc(1, sizeof(Batch));
        tempProd = calloc(1, sizeof(Product));
        if (newBatch == NULL) return;

        line[strcspn(line, "\r\n")] = '\0';
        char *p = strstr(line, "###"), *q = line;
        *p = '\0';
        strcpy(tempProd->pid, q);//q before p

        q = p + 3;
        p = strstr(q, "@@@");
        *p = '\0';
        strcpy(tempProd->name, q);

        q = p + 3;
        p = strstr(q, "&&&");
        *p = '\0';
        strcpy(temp, q);
        newBatch->qty = atoi(temp);

        q = p + 3;
        p = line + strlen(line);
        *p = '\0';
        strcpy(temp, q);
        newBatch->cost = atoi(temp);

        newBatch->batch_id = store->next_batch_id;
        store->next_batch_id++;

        Prod = store->first_product;
        while (Prod != NULL && strcmp(Prod->pid, line) != 0)
            Prod = Prod->next_product;

        if (Prod == NULL) {
            Prod = calloc(1, sizeof(Product));
            store->SKU_cnt++;
            if (Prod == NULL) {//calloc failed
                free(newBatch);
                return;
            }
            strcpy(Prod->pid, tempProd->pid);
            strcpy(Prod->name, tempProd->name);
            Prod->price = -1;
            insert_prod(&store->first_product, Prod);
        }
        add_batch(Prod, newBatch);
        cnt++;
        free(tempProd);
    }
    printf("OK IMPORT %d\n", cnt);
};

void query(Store *store) {
    char pid[N];
    Product *curProd = store->first_product;
    if (scanf("%s", pid) != 1) return;
    while (curProd != NULL) {//strcmp < 0 effectiveness
        Batch *curBatch = curProd->head;
        if (cmp(pid, curProd->pid)) {//PrintQuery();
            printf("QUERY %s %s price=", curProd->pid, curProd->name);
            if (curProd->price == -1) printf("none "); //defined price = -1
            else printf("%d ", curProd->price);
            printf("stock=%d\n", curProd->qty);
            curBatch = curProd->head;
            while (curBatch != NULL) {
                printf("  #%d qty=%d cost=%d\n", curBatch->batch_id, curBatch->qty, curBatch->cost);
                curBatch = curBatch->next_batch;
            }
            return;
        }
        curProd = curProd->next_product;
    }
    printf("ERR NO_PRODUCT\n");
}

void price(Store *store) {//bug
    char pid[N];
    int price;
    Product *curProd = store->first_product;
    if (scanf("%s%d", pid, &price) != 2) return;
    while (curProd != NULL) {
        if (cmp(pid, curProd->pid)) {
            curProd->price = price;
            printf("OK PRICE %s %d\n", pid, price);
            return;
        }
        curProd = curProd->next_product;
    }
    printf("ERR NO_PRODUCT\n");
}

void report(Store *store) {
    printf("REPORT\n");
    Product *curProd = store->first_product;
    while (curProd != NULL) {
        if (curProd->qty > 0)
            printf("  %s stock=%d value=%d\n", curProd->pid, curProd->qty, curProd->value);
        curProd = curProd->next_product;
    }
    printf("REVENUE %d\n", store->revenue);
    printf("COGS %d\n", store->cogs);
    printf("GIFTCOST %d\n", store->giftcost);
    printf("PROFIT %d\n", store->revenue - store->cogs - store->giftcost);
}

void build() {
    FILE *fw = fopen("inventory.txt", "w");
    fprintf(fw, "NEXT BATCH 1\n");
    fprintf(fw, "PRODUCTS 0\n");
    fprintf(fw, "PROMO 0\n");
    fprintf(fw, "TOTALS 0 0 0\n");
    fprintf(fw, "BATCHES 0");
    fclose(fw);
}

void quit() {
    printf("BYE\n");
}

void freeAll(Store *store) {
    free(store->first_product);
    free(store->first_cart);
    free(store);
}