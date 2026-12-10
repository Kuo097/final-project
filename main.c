#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"
#define N 20

int main() {
    char cmd[N] = {};
    //build(); //build inverntory.txt //need to fix
    Store *store_data = calloc(1, sizeof(Store));
    init(store_data);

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
            //save(); //undone
        }
        if (cmp(cmd, "LOAD")) {
            //load(); //undone
        }
        if (cmp(cmd, "QUIT")) {
            quit(); //
            //free();
            freeAll(store_data);
            return 0;
        }
    }
    freeAll(store_data);
    return 0;
}