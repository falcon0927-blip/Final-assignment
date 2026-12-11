#ifndef HEADER
#define HEADER
#define MAXSTRING 129
#define OPEN 1
#define CLOSED 0
#define CHECK_OK 0
#define CHECK_NO_PRICE 1
#define CHECK_INSUFFICIENT 2

struct product {
  char pID[MAXSTRING];
  char name[MAXSTRING];
  int price;
  struct batch *batches;
  struct product *next;
};

struct batch {
  int bID;
  int b_quantity;
  int ucost;
  struct batch *next;
};

struct cart_item {
  struct product *product;
  int quantity;
  struct cart_item *next;
};

struct cart {
  char cartID[MAXSTRING];
  struct cart_item *items;
  struct cart *next;
};

struct promotion {
  int exists;
  char A[MAXSTRING];
  int n_quantity;
  char B[MAXSTRING];
  int percent;
};

// struct for global variables, declared later in main
struct store {
  struct product *products;
  struct cart *carts;
  struct promotion promotion;
  int next_batch_id;
  int rev;
  int cogs;
  int gift_cost;
};

struct product *find_product(struct store *store, const char *pID);
struct product *create_product(const char *pID, const char *name);
void insert_product(struct store *store, struct product *insert);

struct batch *create_batch(int bID, int quantity, int ucost);
void add_batch(struct product *product, struct batch *new_b);

int rem_stock(struct product *product);
int rem_stock_value(struct product *product);

int import(struct store *store, const char *filename);

int price(struct store *store, const char *pID, int price);

int promo(struct store *store, const char *A, const char *B, int n_quantity,
          int percent);
void promo_off(struct store *store);

struct cart *find_cart(struct store *store, const char *cartID);
struct cart *create_cart(const char *cartID);
void add_cart(struct store *store, struct cart *cart);
int new_cart(struct store *store, char *cartID);
struct cart_item *find_cart_item(struct cart *cart, const char *pID);
struct cart_item *create_cart_item(struct product *product, int quantity);
void add_cart_item(struct cart *cart, struct cart_item *new_item);
int add_to_cart(struct store *store, const char *cartID, const char *pID,
                int quantity);

int cart_validate(struct cart *cart, char *error_pid, int *error_code);
int discount(struct store *store, struct cart *cart, struct product *product);
int price_item_total(struct store *store, struct cart *cart,
                     struct cart_item *item);
int price_total(struct store *store, struct cart *cart);
int get_gift_count(int total);
struct batch *get_oldest_batch(struct product *product);
struct product *find_gift(struct store *store);
int consume_stock(struct product *product, int quantity);
void remove_cart(struct store *store, struct cart *cart);
int checkout(struct store *store, char *cartID);

void query_product(struct store *store, const char *pID);
void report_store(struct store *store);

int count_products(struct store *store);
int count_batches(struct store *store);
int save_store(struct store *store, const char *filename);
int load_store(struct store *store, const char *filename);
void clear_store(struct store *store);

#endif