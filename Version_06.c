#include <stdio.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "books.txt"

                         /*structure part */
struct Date {
    int day, month, year;
};

struct Book {int code, age ,sold;
    char name[50];

    double originalPrice , priceAfterAge ,resalePrice ,condition;
   
    struct Date added;
};

struct Book books[MAX];
int totalBooks = 0;

                         /*Function prototypes */

void start(void);
void menu(void);
void calculate(struct Book *b);
void print_book(struct Book b);
struct Book get_book(int i);
int binary_search(struct Book a[], int low, int high, int key);
void search_book(int key, int *pos, int *found);
void sort_by_id(void);
void sort_by_name(void);
void add_book(void);
void show_price(void);
void sell_book(void);
void find_book(void);
void show_value(void);
void shop_rules(void);
void stock_report(void);
void delete_book(void);
void list_books(void);
void search_by_name(void);
void save_to_file(void);
void load_from_file(void);
void end(void);


                         /*!!  MAIN FUNCTION  !!!!!*/

int main(void)
{
    int choice;

    start();/* title*/
    load_from_file();
    printf("\n%d book(s) loaded.\n", totalBooks);

    do {
        menu();
        printf("\nEnter choice (1-11): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add_book(); break;
            case 2: show_price(); break;
            case 3: sell_book(); break;
            case 4: find_book(); break;
            case 5: show_value(); break;
            case 6: shop_rules(); break;
            case 7: stock_report(); break;
            case 8: delete_book(); break;
            case 9: list_books(); break;
            case 10: search_by_name(); break;
            case 11: end(); break;
            default: printf("\nInvalid choice!\n");
        }
    } while (choice <=11 && choice >=1 );

    return 0;
}


void start(void)/* title*/
{
    printf("\n================================\n");
    printf("     SECOND-HAND BOOK EXCHANGE\n");
    printf("================================\n");
}

void menu(void)
{
    printf("\n========== MAIN MENU ==========\n");
    printf("1. Add a book\n");
    printf("2. Show book price\n");
    printf("3. Sell a book\n");
    printf("4. Find book by code\n");
    printf("5. Show book value\n");
    printf("6. Shop rules\n");
    printf("7. Stock report\n");
    printf("8. Delete a book\n");
    printf("9. List all books\n");
    printf("10. Search by name\n");
    printf("11. Save and exit\n");
}


void calculate(struct Book *b)
{
    b->priceAfterAge = b->originalPrice -
                       (b->originalPrice * 0.15 * b->age);

    if (b->priceAfterAge < 0)
        b->priceAfterAge = 0;

    b->resalePrice = b->priceAfterAge * b->condition;
}

struct Book get_book(int i)
{
    return books[i];
}

void print_book(struct Book b)
{
    printf("\nCode: %d\n", b.code);
    printf("Name: %s\n", b.name);
    printf("Original price: %.2lf\n", b.originalPrice);
    printf("Age: %d year(s)\n", b.age);
    printf("Condition factor: %.2lf\n", b.condition);
    printf("Price after age: %.2lf\n", b.priceAfterAge);
    printf("Resale price: %.2lf\n", b.resalePrice);
    printf("Added date: %02d/%02d/%04d\n", b.added.day, b.added.month, b.added.year);

    if (b.sold == 1)
        printf("Status: Sold\n");
    else
        printf("Status: Available\n");
}

int binary_search(struct Book a[], int low, int high, int key)
{
    int mid;

    if (low > high)
        return -1;

    mid = (low + high) / 2;

    if (a[mid].code == key)
        return mid;

    if (key < a[mid].code)
        return binary_search(a, low, mid - 1, key);

    return binary_search(a, mid + 1, high, key);
}

void sort_by_id(void)
{
    int i, j;
    struct Book temp;

    for (i = 1; i < totalBooks; i++) {
        temp = books[i];
        j = i - 1;

        while (j >= 0 && books[j].code > temp.code) {
            books[j + 1] = books[j];
            j--;
        }
        books[j + 1] = temp;
    }
}

void search_book(int key, int *pos, int *found)
{
    sort_by_id();
    *pos = binary_search(books, 0, totalBooks - 1, key);
    *found = (*pos != -1);
}


void add_book(void)
{
    struct Book b;
    int pos, found;

    if (totalBooks >= MAX) {
        printf("\nBook storage is full!\n");
        return;
    }

    printf("\nEnter book code: ");
    scanf("%d", &b.code);
    search_book(b.code, &pos, &found);

    if (b.code <= 0 || found) {
        printf("Invalid or duplicate code!\n");
        return;
    }

    getchar();
    printf("Enter book name: ");
    fgets(b.name, 50, stdin);
    b.name[strcspn(b.name, "\n")] = '\0';

    printf("Enter original price: ");
    scanf("%lf", &b.originalPrice);
    printf("Enter book age (0-7): ");
    scanf("%d", &b.age);
    printf("Enter condition (0.70, 0.80, 0.90): ");
    scanf("%lf", &b.condition);

    printf("Enter added date (day month year): ");
    scanf("%d%d%d", &b.added.day, &b.added.month, &b.added.year);

    if (strlen(b.name) == 0 || b.originalPrice <= 0 || b.age < 0 || b.age > 7 ||(b.condition != 0.70  &&
         b.condition != 0.80 && b.condition != 0.90) || b.added.day < 1 || b.added.day > 31 ||b.added.month < 1 
        || b.added.month > 12 || b.added.year < 2000) 
    {
        printf("\nInvalid book information!\n");
        return;
    }

    b.sold = 0;
    calculate(&b);
    books[totalBooks] = b;
    totalBooks++;

    sort_by_id();
    save_to_file();

    printf("\nBook added successfully!\n");
    print_book(b);
}


void show_price(void)
{
    int key, pos, found;

    printf("\nEnter book code: ");
    scanf("%d", &key);
    search_book(key, &pos, &found);

    if (found)
        printf("Resale price: %.2lf Taka\n", books[pos].resalePrice);
    else
        printf("Book not found!\n");
}

void sell_book(void)
{
    int key, pos, found;

    printf("\nEnter book code to sell: ");
    scanf("%d", &key);
    search_book(key, &pos, &found);

    if (!found)
        printf("Book not found!\n");
    else if (books[pos].sold)
        printf("This book is already sold!\n");
    else {
        books[pos].sold = 1;
        save_to_file();
        printf("Book sold successfully!\n");
    }
}

void find_book(void)
{
    int key, pos, found;

    printf("\nEnter book code: ");
    scanf("%d", &key);
    search_book(key, &pos, &found);

    if (found)
        print_book(get_book(pos));
    else
        printf("Book not found!\n");
}

void show_value(void)
{
    int key, pos, found;

    printf("\nEnter book code: ");
    scanf("%d", &key);
    search_book(key, &pos, &found);

    if (found) {
        printf("Original value: %.2lf\n", books[pos].originalPrice);
        printf("Resale value: %.2lf\n", books[pos].resalePrice);
        printf("Status: %s\n", books[pos].sold ? "Sold" : "Available");
    } else {
        printf("Book not found!\n");
    }
}

void shop_rules(void)
{
    printf("\n========== SHOP RULES ==========\n");
    printf("1. Every book has a unique code.\n");
    printf("2. Book age reduces its price by 15%% per year.\n");
    printf("3. Condition affects the final resale price.\n");
    printf("4. A sold book is not available for sale again.\n");
    printf("5. Maximum 100 books can be stored.\n");
}

void stock_report(void) 
{
    int report[4][2] = {0};
    int i, group, sold = 0, available = 0;
    double originalTotal = 0, resaleTotal = 0;

    for (i = 0; i < totalBooks; i++) {
        group = books[i].age / 2;
        report[group][books[i].sold]++;
        originalTotal += books[i].originalPrice;
        

        if (books[i].sold)
            sold++;
        else {
            available++;
            resaleTotal += books[i].resalePrice;
        }
    }

    printf("\n========== STOCK REPORT ==========\n");
    printf("Total books: %d\n", totalBooks);
    printf("Sold books: %d\n", sold);
    printf("Available books: %d\n", available);
    printf("Original stock value: %.2lf\n", originalTotal);
    printf("Available resale value: %.2lf\n", resaleTotal);

   

    printf("\nAge group\tAvailable\tSold\n");
    printf("0-1 years\t%d\t\t%d\n", report[0][0], report[0][1]);
    printf("2-3 years\t%d\t\t%d\n", report[1][0], report[1][1]);
    printf("4-5 years\t%d\t\t%d\n", report[2][0], report[2][1]);
    printf("6-7 years\t%d\t\t%d\n", report[3][0], report[3][1]);
}


void delete_book(void)
{
    int key, pos, found, i;

    printf("\nEnter book code to delete: ");
    scanf("%d", &key);
    search_book(key, &pos, &found);

    if (!found) {
        printf("Book not found!\n");
        return;
    }

    for (i = pos; i < totalBooks - 1; i++)
        books[i] = books[i + 1];

    totalBooks--;
    save_to_file();
    printf("Book deleted successfully!\n");
}


void list_books(void)
{
    int i;

    if (totalBooks == 0) {
        printf("\nNo books available!\n");
        return;
    }

    sort_by_id();
    printf("\nCODE   BOOK NAME                         PRICE\n");

    for (i = 0; i < totalBooks; i++) 
    {
        struct Book b = get_book(i);
    printf("%-6d %-30s %10.2lf\n",b.code, b.name, b.resalePrice);
    }
}


void sort_by_name(void)
{
    int i, j;
    struct Book temp;

    for (i = 0; i < totalBooks - 1; i++) {
        for (j = 0; j < totalBooks - i - 1; j++) {
            if (strcmp(books[j].name, books[j + 1].name) > 0) {
                temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
}

void search_by_name(void)
{
    char key[50];
    int i, found = 0;

    getchar();
    printf("\nEnter book name or part of name: ");
    fgets(key, 50, stdin);
    key[strcspn(key, "\n")] = '\0';

    sort_by_name();

    for (i = 0; i < totalBooks; i++) {
        if (strstr(books[i].name, key) != NULL)
         {
            print_book(get_book(i));
            found = 1;
        }
    }

    if (!found)
        printf("No matching book found!\n");

    sort_by_id();
}


void save_to_file(void)/*saving */
{
    FILE *fp;
    int i;

    fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    for (i = 0; i < totalBooks; i++) 
    {
        fprintf(fp, "%d|%s|%d|%.2lf|%.2lf|%.2lf|%.2lf|%d|%d|%d|%d\n",books[i].code, books[i].name, books[i].age,
            books[i].originalPrice, books[i].condition,books[i].priceAfterAge, books[i].resalePrice,
              books[i].sold, books[i].added.day,books[i].added.month, books[i].added.year);
    }

    fclose(fp);
}


void load_from_file(void)/*reading from file*/
{
    FILE *fp;
    struct Book b;

    fp = fopen(FILE_NAME, "r");
    if (fp == NULL){
        return;}

    totalBooks = 0;

    while (totalBooks < MAX &&
        fscanf(fp, "%d|%49[^|]|%d|%lf|%lf|%lf|%lf|%d|%d|%d|%d", &b.code, b.name, &b.age, &b.originalPrice,
         &b.condition, &b.priceAfterAge, &b.resalePrice, &b.sold, &b.added.day, &b.added.month, &b.added.year) == 11) 
    {
        calculate(&b);
        books[totalBooks] = b;
        totalBooks++;
    }

    fclose(fp);
    sort_by_id();
}


void end(void)
{
    save_to_file();
    printf("\nThank you for using Second-Hand Book Exchange!\n");
}
