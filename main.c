#include "header.h"
#include <stdio.h>
#include <string.h>

int main(void) {
  struct store store = {0};
  store.next_batch_id = 1;
  char command[MAXSTRING];
  while (scanf("%128s", command) == 1) {

    // import
    if (strcmp(command, "IMPORT") == 0) {
      char filename[MAXSTRING];
      scanf("%128s", filename);
      int old_batch_id = store.next_batch_id;
      if (import(&store, filename)) {
        int batches_imported = store.next_batch_id - old_batch_id;
        printf("OK IMPORT %d\n", batches_imported);
      } else {
        printf("ERR FILE_OPEN\n");
      }
    }

    // price
    else if (strcmp(command, "PRICE") == 0) {

      char pID[MAXSTRING];
      int selling_price;

      scanf("%128s %d", pID, &selling_price);

      if (price(&store, pID, selling_price)) {
        printf("OK PRICE %s %d\n", pID, selling_price);
      } else {
        printf("ERR NO_PRODUCT\n");
      }
    }

    // promo
    else if (strcmp(command, "PROMO") == 0) {
      char A[MAXSTRING];
      char B[MAXSTRING];
      int n_quantity;
      int percent;
      scanf("%128s %d %128s %d", A, &n_quantity, B, &percent);
      if (promo(&store, A, B, n_quantity, percent)) {
        printf("OK PROMO\n");
      } else {
        printf("ERR NO_PRODUCT\n");
      }
    }

    // cart
    else if (strcmp(command, "CART") == 0) {
      char cartID[MAXSTRING];
      scanf("%128s", cartID);
      if (new_cart(&store, cartID)) {
        printf("OK CART %s\n", cartID);
      }
    }

    // add
    else if (strcmp(command, "ADD") == 0) {
      char cartID[MAXSTRING];
      char pID[MAXSTRING];
      int quantity;
      scanf("%128s %128s %d", cartID, pID, &quantity);
      struct cart *cart = find_cart(&store, cartID);
      if (cart == NULL) {
        printf("ERR NO_CART\n");
        continue;
      }
      struct product *product = find_product(&store, pID);
      if (product == NULL) {
        printf("ERR NO_PRODUCT\n");
        continue;
      }
      add_to_cart(&store, cartID, pID, quantity);
      struct cart_item *item = find_cart_item(cart, pID);

      printf("OK ADD %s %s %d\n", cartID, pID, item->quantity);
    }

    // checkout
    else if (strcmp(command, "CHECKOUT") == 0) {
      char cartID[MAXSTRING];
      scanf("%128s", cartID);
      checkout(&store, cartID);
    }

    // query
    else if (strcmp(command, "QUERY") == 0) {
      char pID[MAXSTRING];
      scanf("%128s", pID);
      query_product(&store, pID);
    }
    // report
    else if (strcmp(command, "REPORT") == 0) {
      report_store(&store);
    }

    // save
    else if (strcmp(command, "SAVE") == 0) {
      char filename[MAXSTRING];
      scanf("%128s", filename);
      save_store(&store, filename);
    }

    // load
    else if (strcmp(command, "LOAD") == 0) {
      char filename[MAXSTRING];
      scanf("%128s", filename);
      load_store(&store, filename);
    }
    // quit
    else if (strcmp(command, "QUIT") == 0) {
      clear_store(&store);
      printf("BYE\n");
      return 0;
    }
  }
  clear_store(&store);
  return 0;
}