#include "header.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// helper that find product and returns it
struct product *find_product(struct store *store, const char *pID) {
  struct product *current = store->products;
  while (current != NULL) {
    int comparison = strcmp(current->pID, pID);
    if (comparison == 0) {
      return current;
    } else if (comparison > 0) {
      return NULL;
    }
    current = current->next;
  }
  return NULL;
}

// helper that creates new product and returns it
struct product *create_product(const char *pID, const char *name) {
  struct product *new_p = malloc(sizeof(struct product));
  if (new_p == NULL) {
    return NULL;
  }
  strcpy(new_p->pID, pID);
  strcpy(new_p->name, name);
  new_p->batches = NULL;
  new_p->price = -1;
  new_p->next = NULL;
  return new_p;
}

// helper that inserts product based on product id
void insert_product(struct store *store, struct product *insert) {
  struct product *current;
  struct product *previous = NULL;
  if (store->products == NULL ||
      strcmp(insert->pID, store->products->pID) < 0) {

    insert->next = store->products;
    store->products = insert;
    return;
  }

  current = store->products;
  while (current != NULL && strcmp(current->pID, insert->pID) < 0) {
    previous = current;
    current = current->next;
  }
  insert->next = current;
  previous->next = insert;
}

// help that creates batch
struct batch *create_batch(int bID, int quantity, int ucost) {
  struct batch *new_b = malloc(sizeof(struct batch));
  if (new_b == NULL) {
    return NULL;
  }
  new_b->bID = bID;
  new_b->b_quantity = quantity;
  new_b->ucost = ucost;
  new_b->next = NULL;
  return new_b;
}

// help that appends batch
void add_batch(struct product *product, struct batch *new_b) {
  if (product->batches == NULL) {
    product->batches = new_b;
    return;
  }
  struct batch *current;
  current = product->batches;
  while (current->next != NULL) {
    current = current->next;
  }
  current->next = new_b;
}

// returns stock remaning
int rem_stock(struct product *product) {
  int total = 0;
  struct batch *current = product->batches;
  while (current != NULL) {
    total += current->b_quantity;
    current = current->next;
  }
  return total;
}

// calculates value of remaining stock and returns it
int rem_stock_value(struct product *product) {
  int total = 0;
  struct batch *current = product->batches;
  while (current != NULL) {
    total += current->b_quantity * current->ucost;
    current = current->next;
  }
  return total;
}

int import(struct store *store, const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return 0;
  }

  char line[128 + 1];
  while (fgets(line, sizeof(line), file) != NULL) {

    line[strcspn(line, "\n")] = '\0';
    // find pointer to seperators
    char *separator1 = strstr(line, "###");
    char *separator2 = strstr(separator1 + 3, "@@@");
    char *separator3 = strstr(separator2 + 3, "&&&");
    // split line into strings
    *separator1 = '\0';
    *separator2 = '\0';
    *separator3 = '\0';

    char *pID = line;
    char *name = separator1 + 3;
    char *quantity_string = separator2 + 3;
    char *cost_string = separator3 + 3;
    int quantity = atoi(quantity_string);
    int ucost = atoi(cost_string);
    // find product using helper function
    struct product *product = find_product(store, pID);
    // create product if doesnt exist using helper function
    if (product == NULL) {
      product = create_product(pID, name);

      if (product == NULL) {
        fclose(file);
        return 0;
      }

      insert_product(store, product);
    }
    // create batch using helper func.
    struct batch *new_batch =
        create_batch(store->next_batch_id, quantity, ucost);
    if (new_batch == NULL) {
      fclose(file);
      return 0;
    }
    // append batch to product batch list using helper
    add_batch(product, new_batch);
    // moves on to next batch
    store->next_batch_id++;
  }
  fclose(file);
  return 1;
}

// sets price for given product
int price(struct store *store, const char *pID, int price) {
  struct product *product = find_product(store, pID);

  if (product == NULL) {
    return 0;
  }
  product->price = price;
  return 1;
}

// sets global var promo
int promo(struct store *store, const char *A, const char *B, int n_quantity,
          int percent) {
  if (find_product(store, A) == NULL) {
    return 0;
  }
  if (find_product(store, B) == NULL) {
    return 0;
  }
  strcpy(store->promotion.A, A);
  strcpy(store->promotion.B, B);
  store->promotion.n_quantity = n_quantity;
  store->promotion.percent = percent;
  store->promotion.exists = 1;
  return 1;
}

// turn off promo
void promo_off(struct store *store) { store->promotion.exists = 0; }

// find and return cart with given id
struct cart *find_cart(struct store *store, const char *cartID) {
  struct cart *current = store->carts;

  while (current != NULL) {
    if (strcmp(current->cartID, cartID) == 0) {
      return current;
    }
    current = current->next;
  }

  return NULL;
}

// helper for creating cart
struct cart *create_cart(const char *cartID) {
  struct cart *new_cart = malloc(sizeof(struct cart));
  if (new_cart == NULL) {
    return NULL;
  }
  strcpy(new_cart->cartID, cartID);
  new_cart->items = NULL;
  new_cart->next = NULL;
  return new_cart;
}

// helper to append cart to store cart list
void add_cart(struct store *store, struct cart *cart) {
  if (store->carts == NULL) {
    store->carts = cart;
    return;
  }
  struct cart *current = store->carts;
  while (current->next != NULL) {
    current = current->next;
  }
  current->next = cart;
}

// creates new cart to be used in main
int new_cart(struct store *store, char *cartID) {
  // check if already exists
  if (find_cart(store, cartID) != NULL) {
    return 0;
  }
  struct cart *new_cart = create_cart(cartID);
  if (new_cart == NULL) {
    return 0;
  }
  add_cart(store, new_cart);
  return 1;
}

// helper that finds and returns item in cart
struct cart_item *find_cart_item(struct cart *cart, const char *pID) {
  struct cart_item *current = cart->items;
  while (current != NULL) {
    if (strcmp(current->product->pID, pID) == 0) {
      return current;
    }
    current = current->next;
  }
  return NULL;
}

// helper that creates item in cart
struct cart_item *create_cart_item(struct product *product, int quantity) {
  struct cart_item *new_item = malloc(sizeof(struct cart_item));
  if (new_item == NULL) {
    return NULL;
  }
  new_item->product = product;
  new_item->quantity = quantity;
  new_item->next = NULL;
  return new_item;
}

// helper that adds cart item to cart's item linked list based on pid
void add_cart_item(struct cart *cart, struct cart_item *new_item) {
  struct cart_item *current;
  struct cart_item *previous = NULL;
  if (cart->items == NULL ||
      strcmp(new_item->product->pID, cart->items->product->pID) < 0) {

    new_item->next = cart->items;
    cart->items = new_item;
    return;
  }
  current = cart->items;
  while (current != NULL &&
         strcmp(current->product->pID, new_item->product->pID) < 0) {
    previous = current;
    current = current->next;
  }
  new_item->next = current;
  previous->next = new_item;
}

// uses helper functions to allow item to be added into cart
int add_to_cart(struct store *store, const char *cartID, const char *pID,
                int quantity) {
  // find cart
  struct cart *cart = find_cart(store, cartID);
  if (cart == NULL) {
    return 0;
  }
  // find product
  struct product *product = find_product(store, pID);
  if (product == NULL) {
    return 0;
  }
  struct cart_item *item = find_cart_item(cart, pID);
  // if item already exists quantity add on
  if (item != NULL) {
    item->quantity += quantity;
    return 1;
  }
  // if dont exist create it
  struct cart_item *new_item = create_cart_item(product, quantity);
  if (new_item == NULL) {
    return 0;
  }
  add_cart_item(cart, new_item);
  return 1;
}

// validates cart
int cart_validate(struct cart *cart, char *error_pid, int *error_code) {
  struct cart_item *item = cart->items;
  while (item != NULL) {
    // if price DNE
    if (item->product->price == -1) {
      strcpy(error_pid, item->product->pID);
      *error_code = CHECK_NO_PRICE;
      return 0;
    }

    // if stock insufficient
    if (rem_stock(item->product) < item->quantity) {
      strcpy(error_pid, item->product->pID);
      *error_code = CHECK_INSUFFICIENT;
      return 0;
    }
    item = item->next;
  }
  return 1;
}

// return percentage of price customer needs to pay for product B
int discount(struct store *store, struct cart *cart, struct product *product) {
  // if no promotion
  if (store->promotion.exists == 0) {
    return 100;
  }
  // if 2nd product id doesnt match B
  if (strcmp(product->pID, store->promotion.B) != 0) {
    return 100;
  }
  struct cart_item *item = find_cart_item(cart, store->promotion.A);
  // if product A not in cart
  if (item == NULL) {
    return 100;
  }
  // if quantity of A not sufficient for promotion
  if (item->quantity < store->promotion.n_quantity) {
    return 100;
  }
  // failing all alove condition means discount allowed
  return store->promotion.percent;
}

// gets discount percentage from helper, applies to price and returns
int price_item_total(struct store *store, struct cart *cart,
                     struct cart_item *item) {
  int percent = discount(store, cart, item->product);

  return (item->product->price * item->quantity * percent + 50) / 100;
}

// calculates total of all items, using helper that calculates each indidvidual
// price
int price_total(struct store *store, struct cart *cart) {
  int total = 0;
  struct cart_item *item = cart->items;
  while (item != NULL) {
    total += price_item_total(store, cart, item);
    item = item->next;
  }
  return total;
}

int get_gift_count(int total) { return total / 1000; }

// helper to find oldest batch
struct batch *get_oldest_batch(struct product *product) {
  return product->batches;
}

// finds best gift based on price difference, if difference same choose
// smallest pID
struct product *find_gift(struct store *store) {
  struct product *current = store->products;
  struct product *best = NULL;
  int best_difference = 0;
  while (current != NULL) {
    // price must exist
    if (current->price != -1 && current->batches != NULL) {
      // must have stock left
      if (rem_stock(current) > 0) {
        struct batch *oldest = get_oldest_batch(current);
        int difference = (current->price) - (oldest->ucost);

        if (best == NULL || difference < best_difference ||
            (difference == best_difference &&
             strcmp(current->pID, best->pID) < 0)) {
          best = current;
          best_difference = difference;
        }
      }
    }
    current = current->next;
  }

  return best;
}

// consumes stock, returns cost of the consumption
int consume_stock(struct product *product, int quantity) {
  int cost = 0;
  while (quantity > 0) {
    struct batch *current = product->batches;
    int taken;
    // if not enough stock, consume all from this batch and go to next one
    if (current->b_quantity <= quantity) {
      taken = current->b_quantity;
      cost += taken * current->ucost;
      quantity -= taken;
      product->batches = current->next;
      free(current);
      // if enough stock for quantity demanded
    } else {
      taken = quantity;
      cost += taken * current->ucost;
      current->b_quantity -= taken;
      quantity = 0;
    }
  }
  return cost;
}

// int gift_cost = consume_stock(gift_product, 1);

// closes cart after checkout succeeds/fails, frees the items from each cart
// then the cart itself
void remove_cart(struct store *store, struct cart *cart) {
  struct cart *current = store->carts;
  struct cart *previous = NULL;
  while (current != NULL) {
    if (current == cart) {
      if (previous == NULL) {
        store->carts = current->next;
      } else {
        previous->next = current->next;
      }
      struct cart_item *item = current->items;
      while (item != NULL) {
        struct cart_item *next = item->next;
        free(item);
        item = next;
      }
      free(current);
      return;
    }
    previous = current;
    current = current->next;
  }
}

int checkout(struct store *store, char *cartID) {
  struct cart *target_cart = find_cart(store, cartID);

  if (target_cart == NULL) {
    printf("ERR NO_CART\n");
    return 0;
  }
  char error_pid[MAXSTRING];
  int error_code;
  if (cart_validate(target_cart, error_pid, &error_code) == 0) {
    if (error_code == CHECK_NO_PRICE) {
      printf("ERR NO_PRICE\n");
    } else if (error_code == CHECK_INSUFFICIENT) {
      printf("ERR INSUFFICIENT %s\n", error_pid);
    }
    remove_cart(store, target_cart);

    return 0;
  }

  int total = price_total(store, target_cart);

  int cost = 0;
  struct cart_item *item = target_cart->items;
  while (item != NULL) {
    cost += consume_stock(item->product, item->quantity);
    item = item->next;
  }

  printf("RECEIPT %s\n", target_cart->cartID);
  item = target_cart->items;
  while (item != NULL) {
    int percent = discount(store, target_cart, item->product);
    int subtotal = price_item_total(store, target_cart, item);

    if (percent == 100) {
      printf("  %s x%d @%d = %d\n", item->product->pID, item->quantity,
             item->product->price, subtotal);
    } else {
      printf("  %s x%d @%d *%d%% = %d\n", item->product->pID, item->quantity,
             item->product->price, percent, subtotal);
    }
    item = item->next;
  }
  printf("TOTAL %d\n", total);
  printf("COST %d\n", cost);

  int gift_count = get_gift_count(total);
  int gifts_given = 0;
  int gift_cost = 0;

  for (int i = 0; i < gift_count; i++) {

    struct product *gift = find_gift(store);

    // if no available gift
    if (gift == NULL) {
      break;
    }
    struct batch *oldest = get_oldest_batch(gift);

    int unit_cost = oldest->ucost;
    gift_cost += consume_stock(gift, 1);
    gifts_given++;
    printf("GIFT %s @%d\n", gift->pID, unit_cost);
  }
  if (gifts_given == 0) {
    printf("GIFT none\n");
  }
  // if not enough gifts to give
  else if (gifts_given < gift_count) {
    printf("GIFT_SHORT %d\n", gift_count - gifts_given);
  }

  int profit = total - cost - gift_cost;
  printf("PROFIT %d\n", profit);
  store->rev += total;
  store->cogs += cost;
  store->gift_cost += gift_cost;
  remove_cart(store, target_cart);

  return 1;
}

// lets user query product, using helper function find product
void query_product(struct store *store, const char *pID) {
  struct product *product = find_product(store, pID);
  if (product == NULL) {
    printf("ERR NO_PRODUCT\n");
    return;
  }
  int stock = rem_stock(product);
  printf("QUERY %s %s price=", product->pID, product->name);
  if (product->price == -1) {
    printf("none");
  } else {
    printf("%d", product->price);
  }
  printf(" stock=%d\n", stock);
  struct batch *batch = product->batches;
  while (batch != NULL) {
    printf("  #%d qty=%d cost=%d\n", batch->bID, batch->b_quantity,
           batch->ucost);

    batch = batch->next;
  }
}

// reports store stats
void report_store(struct store *store) {
  printf("REPORT\n");
  struct product *product = store->products;
  while (product != NULL) {
    int stock = rem_stock(product);
    if (stock > 0) {
      int value = rem_stock_value(product);
      printf("  %s stock=%d value=%d\n", product->pID, stock, value);
    }
    product = product->next;
  }
  printf("REVENUE %d\n", store->rev);
  printf("COGS %d\n", store->cogs);
  printf("GIFTCOST %d\n", store->gift_cost);
  int profit = store->rev - store->cogs - store->gift_cost;
  printf("PROFIT %d\n", profit);
}

// helper to count products
int count_products(struct store *store) {
  int count = 0;
  struct product *current = store->products;
  while (current != NULL) {
    count++;
    current = current->next;
  }
  return count;
}

// helper to count number of batches
int count_batches(struct store *store) {
  int count = 0;
  struct product *product = store->products;
  while (product != NULL) {
    struct batch *batch = product->batches;
    while (batch != NULL) {
      if (batch->b_quantity > 0) {
        count++;
      }
      batch = batch->next;
    }
    product = product->next;
  }

  return count;
}

// save store using helpers
int save_store(struct store *store, const char *filename) {
  FILE *file = fopen(filename, "w");
  if (file == NULL) {
    printf("ERR FILE_OPEN\n");
    return 0;
  }
  fprintf(file, "NEXT_BATCH %d\n", store->next_batch_id);

  // saves prodyucts in ID order
  int product_count = count_products(store);
  fprintf(file, "PRODUCTS %d\n", product_count);
  struct product *product = store->products;
  while (product != NULL) {
    fprintf(file, "%s %d\n", product->pID, product->price);
    fprintf(file, "%s\n", product->name);
    product = product->next;
  }

  // saves promo
  if (store->promotion.exists) {
    fprintf(file, "PROMO 1\n");
    fprintf(file, "%s %d %s %d\n", store->promotion.A,
            store->promotion.n_quantity, store->promotion.B,
            store->promotion.percent);

  } else {
    fprintf(file, "PROMO 0\n");
  }
  // saves totals
  fprintf(file, "TOTALS %d %d %d\n", store->rev, store->cogs, store->gift_cost);
  // saves batches in FIFO order
  int batch_count = count_batches(store);
  fprintf(file, "BATCHES %d\n", batch_count);
  product = store->products;
  while (product != NULL) {
    struct batch *batch = product->batches;
    while (batch != NULL) {
      if (batch->b_quantity > 0) {
        fprintf(file, "%s %d %d %d\n", product->pID, batch->bID,
                batch->b_quantity, batch->ucost);
      }

      batch = batch->next;
    }

    product = product->next;
  }
  fclose(file);
  printf("OK SAVE\n");
  return 1;
}

void clear_store(struct store *store) {

  // free carts
  struct cart *cart = store->carts;
  while (cart != NULL) {
    struct cart *next_cart = cart->next;
    struct cart_item *item = cart->items;
    // free item in cart
    while (item != NULL) {
      struct cart_item *next_item = item->next;
      free(item);
      item = next_item;
    }
    free(cart);
    cart = next_cart;
  }
  store->carts = NULL;
  // free products
  struct product *product = store->products;
  while (product != NULL) {
    struct product *next_product = product->next;
    struct batch *batch = product->batches;
    while (batch != NULL) {
      struct batch *next_batch = batch->next;
      free(batch);
      batch = next_batch;
    }
    free(product);
    product = next_product;
  }
  store->products = NULL;
  // resets promotion state
  store->promotion.exists = 0;
}

int load_store(struct store *store, const char *filename) {
  FILE *file = fopen(filename, "r");

  if (file == NULL) {
    printf("ERR FILE_OPEN\n");
    return 0;
  }

  /*
   * The file is known to be valid,
   * so we can now replace the current data.
   */
  clear_store(store);

  char line[129];

  /* -------------------------
     NEXT_BATCH
     ------------------------- */

  fgets(line, sizeof(line), file);

  sscanf(line, "NEXT_BATCH %d", &store->next_batch_id);

  /* -------------------------
     PRODUCTS
     ------------------------- */

  fgets(line, sizeof(line), file);

  int product_count;

  sscanf(line, "PRODUCTS %d", &product_count);

  for (int i = 0; i < product_count; i++) {

    /*
     * Read:
     * <pid> <price>
     */

    char pID[MAXSTRING];
    int price;

    fgets(line, sizeof(line), file);

    sscanf(line, "%31s %d", pID, &price);

    /*
     * Read the entire name line.
     */

    char name[MAXSTRING];

    fgets(name, sizeof(name), file);

    name[strcspn(name, "\n")] = '\0';
    // creates product
    struct product *product = create_product(pID, name);
    product->price = price;
    insert_product(store, product);
  }

  // promo part
  fgets(line, sizeof(line), file);
  int promo_count;
  sscanf(line, "PROMO %d", &promo_count);
  if (promo_count == 1) {
    fgets(line, sizeof(line), file);
    sscanf(line, "%31s %d %31s %d", store->promotion.A,
           &store->promotion.n_quantity, store->promotion.B,
           &store->promotion.percent);

    store->promotion.exists = 1;
  } else {
    store->promotion.exists = 0;
  }

  // totals part
  fgets(line, sizeof(line), file);
  sscanf(line, "TOTALS %d %d %d", &store->rev, &store->cogs, &store->gift_cost);
  fgets(line, sizeof(line), file);
  int batch_count;
  sscanf(line, "BATCHES %d", &batch_count);
  for (int i = 0; i < batch_count; i++) {
    int bID;
    int quantity;
    int ucost;
    char pID[MAXSTRING];
    fgets(line, sizeof(line), file);
    sscanf(line, "%31s %d %d %d", pID, &bID, &quantity, &ucost);
    struct product *product = find_product(store, pID);
    struct batch *batch = create_batch(bID, quantity, ucost);
    add_batch(product, batch);
  }
  fclose(file);
  printf("OK LOAD\n");
  return 1;
}