#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"
#define N 20

int main() {
    char cmd[N] = {};
    //build(); //build inverntory.txt //need to fix
    Store *store_data = calloc(1, sizeof(Store));
    store_data->next_batch_id = 1;

    while (1) {
        //fgets(input, N, stdin);
        scanf("%s", cmd);
        if (cmp(cmd, "IMPORT")){//if no import?
            char filename[100];
            scanf("%s", filename);
            FILE *fr = fopen(filename, "r");
            if (fr == NULL) {
                puts("ERR FILE_OPEN");
            } else {
                import(fr, store_data); // not done fix
                fclose(fr);
            }
        }
        if (cmp(cmd, "QUERY")) {
            query(store_data);
        }
        if (cmp(cmd, "PRICE")) {
            price(store_data);
        }
        if (cmp(cmd, "REPORT")) {
            report(store_data);
        }
        if (cmp(cmd, "PROMO")) {
            Promo *pro = calloc(1, sizeof(Promo));
            scanf("%s%d%s%d", pro->pidA, &pro->n, pro->pidB, &pro->p);
            store_data->promo = pro;
            printf("OK PROMO\n");
        }
        if (cmp(cmd, "CART")) {
            cart(store_data);
        }
        if (cmp(cmd, "ADD")) {
            add(store_data);
        }
        if (cmp(cmd, "CHECKOUT")) {
            checkout(store_data);
        }
        if (cmp(cmd, "SAVE")) {
            char fn[100];
            scanf("%s", fn);
            FILE *fw = fopen(fn, "w");
            if (fw == NULL) {
                puts("ERR FILE_OPEN");
            } else {
                save(fw, store_data); // not done
                fclose(fw);
                puts("OK SAVE");
            }
        }
        if (cmp(cmd, "LOAD")) {
            char fn[100];
            scanf("%s", fn);
            FILE *fr = fopen(fn, "r");
            if (fr == NULL) {
                puts("ERR FILE_OPEN");
            } else {
                freeAll(store_data);
                memset(store_data, 0, sizeof(Store));
                load(fr, store_data); // not done
                fclose(fr);
                puts("OK LOAD");
            }
        }
        if (cmp(cmd, "QUIT")) {
            quit();
            freeAll(store_data);
            free(store_data);
            return 0;
        }
    }
}