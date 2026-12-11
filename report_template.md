# Final Project Report: Store Inventory and Multi-Batch Pricing System

<!--
HOW TO USE THIS TEMPLATE (delete this comment block before you submit)

1. Keep every section number and heading as written, in English and in this order.
   Do not remove, merge or reorder sections.
2. You may write the content in Chinese or in English.
3. Delete all "> Guide:" blocks and replace every <placeholder> before you submit.
4. Explain in your own words, and name the file and function for each point,
   e.g. "store.c: take_fifo()". Short and specific is better than long.
5. Export the report as report.pdf and put it in the root of your repo.
-->

## 0. Basic Information

| Item | Content |
| --- | --- |
| Name | 王德元 |
| Student ID | <115550055> |
| GitHub repo URL | <https://github.com/...> |
| Development environment | Windows11, VScode, gcc 15.2.0 |
| Did you use AI? | Yes |

## 1. Program Structure

> Guide: One row per `.c` and `.h` file: its job and its main functions. Then explain
> in a few sentences how `main` handles one command, from reading the line to calling
> the function in another file.

| File | Job | Main functions / contents |
| --- | --- | --- |
| `<main.c>` | Reads commands from stdin, gets arguments and calls the helper functions, prints required output | main, handles commands, IMPORT, PRICE, PROMO, CART, ADD, CHECKOUT, QUERY, REPORT, SAVE, LOAD, and QUIT |
| `<functions.c>` | Contains function declarations for the helpers, including linked list operations, managing inventory, carts, checkout, promos, gifts, and file operations | 
Product functions, import, price, promo,cart functions, cart_validate, checkout, find_gift, consume_stock, query_product, report_store, save_store, load_store, clear_store|
| `<header.h>` | Global #defines, defines structs and linked lists, as well as function prototyping | struct product, struct batch, struct cart_item, struct cart, struct promotion, struct store, and function prototypes |

When program starts main creates initialized struct store, main then keeps scanning in commands, we use strcmp to identify the command and call the corresponding helper functions to do their actions, we then print the required message. For example when import is called main calls the import helper function to import batches according to the file provided.

## 2. Data Structures

> Guide: Show your structs and explain the fields that are not obvious. Draw how the
> products, batches and carts link together (a hand drawing or any tool is fine).
> Then answer briefly:
> - How do you keep the batches of a product in FIFO order?
> - When is a batch freed, and how do you free all memory at QUIT?

```c
<your struct definitions>
```

<diagram>

<answers>

## 3. Key Logic

> Guide: Explain how your code does the parts below. Pseudocode or a few steps
> with function names is enough; do not repeat the assignment text.

### 3.1 IMPORT

> Guide: How do you split a stock file line into ID, name, quantity and unit cost,
> keeping the name exactly as given (including spaces)? How are batch IDs assigned,
> and what happens when the product already exists?

My code splits the line into ID, name, quantity, and unit cost by using the strstr function, which returns a pointer to the first instance of the seperators ###, @@@, and &&&, add three and we get a pointer to the string between the separators, we then set the previous initial separators as \0 and we get ourselves four separate strings.

Spaces are preserved because the name is just whatever is between the separators, including white spaces.

We search for the product with find_product,(strcmp again) if product doesnt exist we create_product and insert_product into product list in ASCII order. If the product does exist we return the existing produc. Both cases a new batch is created using create_batch, and appended with add_batch to the product. 

### 3.2 CHECKOUT

> Guide: How do you make sure a failed CHECKOUT changes no stock or totals? How do you
> take stock by FIFO across several batches? How do you choose each gift?

First, checkout finds the cart, if doesnt exist, it prints ERR NO_CART.Then we use cart_validate, checking if a price exists and if enough stock exists, in the case that an error is found, checkout prints the error message and removes the cart. Since validation happens before consume_stock or any totals are updated, a failed checkout does not change the inventory or accumulated totals.

consume_stock takes required quantity from oldest batch, continuing to later batches if needed, since batch is order we do this easily by just starting from the head of the list. We choose each gift with find_gift, it goes through avaiable products and keeps track of the one with smallest price-oldest batch unit cost, if there is tie we choose one with smaller product ID

### 3.3 SAVE and LOAD

> Guide: How does LOAD rebuild the lists with the same batch IDs and FIFO order? How
> do you read back a product name that contains spaces?


Products are recreated using create_product and inserted using insert_product.For batches, the batch ID, quantity, and unit cost are saved and can be read again to create new batches. They are added to each product in the same order as they appeared in the save file, preserving FIFO order. The saved NEXT_BATCH value is restored directly rather than being calculated again.

For each product, load_store reads the product ID and price from one line and then reads the entire next line as the product name using fgets. The newline is removed using strcspn, so names containing spaces can be restored correctly.




### 3.4 Error Handling

> Guide: Where in your code is each error detected? If an ADD command has both a
> closed cart and an unknown product, which error do you print, and how does your
> code make sure of it? If LOAD cannot open the file, how do you make sure the
> current data stays unchanged?
ERR NO_PRODUCT is detected when find_product() returns NULL. This is used in commands such as PRICE, PROMO, and QUERY.
ERR NO_CART is detected when find_cart returns NULL, for example in the ADD command.
ERR NO_PRICE is detected during checkout by cart_validate, when a product in the cart has price == -1.
ERR INSUFFICIENT product id is also detected by cart_validate, when rem_stock() is less than the quantity requested.
ERR FILE_OPEN is detected by import, save_store, or load_store when fopen fails.

The program prints ERR NO_CART, the program makes sure by checking the cart before checking the product, so if both are invalid, the first check fails and continue skips the product check, guaranteeing that ERR NO_CART has priority.

load_store() tries to open the file before clearing the existing store, if fopen fails, the function returns immediately and does not call clear_store, so products, batches, carts, and totals are unchanged.


## 4. Testing

> Guide: Paste the output of `./checker` for the submitted version. If you wrote your
> own tests, list a few and what each one checks; otherwise delete the table. If any
> test fails or any feature is missing, say so.

```text
<checker output>
```
PASS P01
PASS P02
PASS P03
PASS P04
PASS P05
PASS P06
PASS P07
PASS P08
PASS P09
PASS P10

| # | What it checks | Result |
| --- | --- | --- |
| 1 | <...> | <Pass/Fail> |

Known issues: <... or "None known.">

## 5. Problems and Fixes

> Guide: The problems that cost you the most time. Add more blocks as needed.

### Problem 1: <short title>

- **Problem:** <what went wrong and how you noticed>
- **Cause:** <the real reason>
- **Fix:** <what you changed, in which file and function>

Sorry i left this til last minute cant really think of anything off the top of my head there definitely were problems like my code wouldnt compile because of synatx errors and whatnot, functions also had problems but again i dont have time to describe
 

## 6. AI Usage

> Guide: Required. If you did not use AI, write only "I did not use any AI tools in
> this project." and delete the rest of this section.
> Otherwise, fill in the table and add one row per main use.

| Item | Content |
| --- | --- |
| AI tools used | Chatgpt|
| Overall amount |Asked it to summarise assignment pdf and break down into steps for me to do, find bugs in my code, and also helped me extensively with checkout and load_store functions |

| # | What you used it for | What you adopted, changed or rejected | How you verified it |
| --- | --- | --- | --- |
| 1 | <...> | <...> | <...> |
