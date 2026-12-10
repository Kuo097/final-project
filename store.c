#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "store.h"
#define M 150
#define N 40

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
        pp = &(*pp)->next_prod;
    }
    newProd->next_prod = *pp;
    *pp = newProd;
}//why need double pointer because transfer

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
        store->batch_cnt++;
        newBatch = calloc(1, sizeof(Batch));
        tempProd = calloc(1, sizeof(Product));
        if (newBatch == NULL) exit(1);
        if (tempProd == NULL) exit(1);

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

        Prod = store->first_prod;
        while (Prod != NULL && strcmp(Prod->pid, line) != 0)
            Prod = Prod->next_prod;

        if (Prod == NULL) {
            Prod = calloc(1, sizeof(Product));
            store->SKU_cnt++;
            if (Prod == NULL) {//calloc failed
                free(newBatch);
                exit(1);
            }
            strcpy(Prod->pid, tempProd->pid);
            strcpy(Prod->name, tempProd->name);
            Prod->price = -1;
            insert_prod(&store->first_prod, Prod);
        }
        add_batch(Prod, newBatch);
        cnt++;
        free(tempProd);
    }
    printf("OK IMPORT %d\n", cnt);
};

void query(Store *store) {
    char pid[N];
    Product *curProd = store->first_prod;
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
        curProd = curProd->next_prod;
    }
    printf("ERR NO_PRODUCT\n");
}

void price(Store *store) {//bug
    char pid[N];
    int price;
    Product *curProd = store->first_prod;
    if (scanf("%s%d", pid, &price) != 2) return;
    while (curProd != NULL) {
        if (cmp(pid, curProd->pid)) {
            curProd->price = price;
            printf("OK PRICE %s %d\n", pid, price);
            return;
        }
        curProd = curProd->next_prod;
    }
    printf("ERR NO_PRODUCT\n");
}

void report(Store *store) {
    printf("REPORT\n");
    Product *curProd = store->first_prod;
    while (curProd != NULL) {
        if (curProd->qty > 0)
            printf("  %s stock=%d value=%d\n", curProd->pid, curProd->qty, curProd->value);
        curProd = curProd->next_prod;
    }
    printf("REVENUE %d\n", store->revenue);
    printf("COGS %d\n", store->cogs);
    printf("GIFTCOST %d\n", store->giftcost);
    printf("PROFIT %d\n", store->revenue - store->cogs - store->giftcost);
}

void save(FILE *fw, Store *store) {
    Product *curProd = store->first_prod;
    fprintf(fw, "NEXT_BATCH %d\n", store->next_batch_id);

    fprintf(fw, "PRODUCTS %d\n", store->SKU_cnt);
    while (curProd != NULL) {
        fprintf(fw, "%s %d\n", curProd->pid, curProd->price);
        fprintf(fw, "%s\n", curProd->name);
        curProd = curProd->next_prod;
    }

    fprintf(fw, "PROMO ");
    if (store->promo != NULL) {
        Promo *pro = store->promo;
        fprintf(fw, "1\n");
        fprintf(fw, "%s %d %s %d\n", pro->pidA, pro->n, pro->pidB, pro->p);
    }
    else fprintf(fw, "0\n");
    fprintf(fw, "TOTALS %d %d %d\n", store->revenue, store->cogs, store->giftcost);

    fprintf(fw, "BATCHES %d\n", store->batch_cnt);
    curProd = store->first_prod;
    while (curProd != NULL) {
        Batch *curBatch = curProd->head;
        if (curProd->qty > 0) {
            while (curBatch != NULL) {
                fprintf(fw, "%s %d %d %d\n", curProd->pid, curBatch->batch_id, curBatch->qty, curBatch->cost);
                curBatch = curBatch->next_batch;
            }
        }
        curProd = curProd->next_prod;
    }   

}

void load(FILE *fr, Store *store) {
    fscanf(fr, " NEXT_BATCH %d", &store->next_batch_id);
    fscanf(fr, " PRODUCTS %d", &store->SKU_cnt);
    if (store->SKU_cnt > 0) {
        for (int i = 0; i < store->SKU_cnt; i++) {
            Product *newProd = calloc(1, sizeof(Product));
            fscanf(fr, "%s%d", newProd->pid, &newProd->price);
            while (fgetc(fr) != '\n');
            char line[M];
            fgets(line, M, fr);
            line[strcspn(line, "\r\n")] = '\0';
            strcpy(newProd->name, line);

            if (store->last_prod == NULL) store->first_prod = newProd;
            else store->last_prod->next_prod = newProd;
            store->last_prod = newProd;
        }
    }
    int tmp;
    fscanf(fr, " PROMO %d", &tmp);
    if (tmp == 1) {
        Promo *pro = calloc(1, sizeof(Promo));
        if (pro == NULL) exit(1);
        fscanf(fr, "%s%d%s%d", pro->pidA, &pro->n, pro->pidB, &pro->p);
        store->promo = pro;
    }
    fscanf(fr, " TOTALS %d %d %d", &store->revenue, &store->cogs, &store->giftcost);
    fscanf(fr, " BATCHES %d", &store->batch_cnt);
    if (store->batch_cnt > 0) {
        for (int i = 0; i < store->batch_cnt; i++) {
            Batch *newBatch = calloc(1, sizeof(Batch));
            char pid[N];
            fscanf(fr, "%s%d%d%d", pid, &newBatch->batch_id, &newBatch->qty, &newBatch->cost);
            Product *curProd = store->first_prod;
            while (curProd != NULL && strcmp(curProd->pid, pid) != 0)
                curProd = curProd->next_prod;
            add_batch(curProd, newBatch);
        }
    }
}

void quit() {
    printf("BYE\n");
}

void freeAll(Store *store) {
    Product *curProd = store->first_prod;
    while (curProd != NULL) {
        Product *nextProd = curProd->next_prod;
        Batch *curBatch = curProd->head;
        while (curBatch != NULL) {
            Batch *nextBatch = curBatch->next_batch;
            free(curBatch);
            curBatch = nextBatch;
        }
        free(curProd);
        curProd = nextProd;
    }

    Carts *curCart = store->first_cart;
    while (curCart != NULL) {
        Carts *nextCart = curCart->next;
        CartItem *curItem = curCart->first_item;
        while (curItem != NULL) {
            CartItem *nextItem = curItem->next;
            free(curItem);
            curItem = nextItem;
        }
        free(curCart);
        curCart = nextCart;
    }

    free(store->promo);
}