#include <stdio.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "books.txt"

/*      global variables          !!!!! */

int Book_Code[MAX];
char Book_Name[MAX][50];
int age[MAX];
double Original_price[MAX];
double Condition_factor[MAX];
double Price_after_age[MAX];
double Resale_price[MAX];
int bookSold[MAX];

int totalBooks = 0;


/*      FUNCTION Prototypes           !!!!! */


void start(void);
void show_menu(void);
void calculation(int i);
void print_result(int i);
void search_book(int key, int *pos, int *found);

void add_book(void);
void show_book_price(void);
void sell_book(void);
void find_book(void);
void current_book_value(void);
void shop_rules(void);
void stock_report(void);

void delete_book(void);
void list_books(void);

void save_to_file(void);
void load_from_file(void);
void end(void);


/*          MAIN CODE !!!!!!!!!! */
int main(void)
{
    int choice;

    start();
    load_from_file();

    printf("\n%d books loaded\n", totalBooks);

    do
    {
        show_menu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                add_book();
                break;

            case 2:
                show_book_price();
                break;

            case 3:
                sell_book();
                break;

            case 4:
                find_book();
                break;

            case 5:
                current_book_value();
                break;

            case 6:
                shop_rules();
                break;

            case 7:
                stock_report();
                break;

            case 8:
                end();
                break;

           
            case 9:
                delete_book();
                break;

            case 10:
                list_books();
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while(choice != 8);

    return 0;
}


/* !!!!!!!!!      FUNCTIONS           !!!!! */

void start(void)/*start screen*/
{
    printf("\n================================\n");
    printf("\tSECOND-HAND BOOK EXCHANGE\n");
    printf("================================\n");
}

void show_menu(void) 
{
    printf("\n========== MAIN MENU ==========\n");

    printf("1. Add a book\n");
    printf("2. Show book price\n");
    printf("3. Sell a book\n");
    printf("4. Find a book by ID\n");
    printf("5. Show book value\n");
    printf("6. Shop rules\n");
    printf("7. Stock report\n");
    printf("8. Exit\n");
    printf("9. Delete a book\n");
    printf("10. List all books\n");
}

void calculation(int i)
{
    Price_after_age[i] = Original_price[i] - (Original_price[i] * 0.15 * age[i]);

    if(Price_after_age[i] < 0){
        Price_after_age[i] = 0;}

    Resale_price[i] = Price_after_age[i] * Condition_factor[i];
}

void print_result(int i) /*book information */
{
    printf("\n========== BOOK DETAILS ==========\n");

    printf("Book Code: %d\n", Book_Code[i]);
    printf("Book Name: %s\n", Book_Name[i]);
    printf("Original Price: %.2lf\n", Original_price[i]);
    printf("Book Age: %d\n", age[i]);
    printf("Condition Factor: %.2lf\n", Condition_factor[i]);
    printf("Price After Age: %.2lf\n", Price_after_age[i]);
    printf("Resale Price: %.2lf\n", Resale_price[i]);

    if(bookSold[i] == 1)
        printf("Status: Sold\n");
    else
        printf("Status: Not Sold\n");
}

void search_book(int key, int *pos, int *found)
{
    int i;

    *pos = -1;
    *found = 0;

    for(i = 0; i < totalBooks; i++)
    {
        if(Book_Code[i] == key)
        {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

void add_book(void)
{
    int pos, found;
    int i = totalBooks;

    if(totalBooks >= MAX)
    {
        printf("\nStorage is full!\n");
        return;
    }

    printf("\nEnter book code: ");
    scanf("%d", &Book_Code[i]);

    search_book(Book_Code[i], &pos, &found);

    if(Book_Code[i] <= 0 || found == 1)
    {
        printf("\nInvalid or duplicate book code!\n");
        return;
    }

    getchar();

    printf("Enter book name: ");
    fgets(Book_Name[i], 50, stdin);

    Book_Name[i][strcspn(Book_Name[i], "\n")] = '\0';

    if(strlen(Book_Name[i]) == 0 )
    {
        printf("\nInvalid book name!\n");
        return;
    }

    printf("Enter original price: ");
    scanf("%lf", &Original_price[i]);

    printf("Enter book age (0-7): ");
    scanf("%d", &age[i]);

    printf("Enter condition factor (0.70, 0.80, 0.90): ");
    scanf("%lf", &Condition_factor[i]);

    if(Original_price[i] <= 0 ||age[i] < 0 || age[i] > 7 || 
     (Condition_factor[i] != 0.70 && Condition_factor[i] != 0.80 && Condition_factor[i] != 0.90))
    {
        printf("\nInvalid information!\n");
        return;
    }

    bookSold[i] = 0;

    calculation(i);

    totalBooks++;

    printf("\nBook added successfully!\n");

    print_result(i);

    save_to_file();
}

void show_book_price(void)
{
    int key, pos, found;

    printf("\nEnter book code: ");
    scanf("%d", &key);

    search_book(key, &pos, &found);

    if(found == 1)
        printf("\nResale Price: %.2lf Taka\n", Resale_price[pos]);
    else
        printf("\nBook not found!\n");
}

void sell_book(void)
{
    int key, pos, found;

    printf("\nEnter book code to sell: ");
    scanf("%d", &key);

    search_book(key, &pos, &found);

    if(found == 0)
        printf("\nBook not found!\n");

    else if(bookSold[pos] == 1)
        printf("\nAlready sold!\n");

    else
    {
        bookSold[pos] = 1;
        printf("\nBook sold successfully!\n");
        save_to_file();
    }
}

void find_book(void)/* Find book by id */
{
    int key, pos, found;

    printf("\nEnter book code: ");
    scanf("%d", &key);

    search_book(key, &pos, &found);

    if(found == 1)
        print_result(pos);
    else
        printf("\nBook not found!\n");
}

void current_book_value(void)
{
    int key, pos, found;

    printf("\nEnter book code: ");
    scanf("%d", &key);

    search_book(key, &pos, &found);

    if(found == 1)
    {
        printf("\nOriginal Value: %.2lf\n", Original_price[pos]);
        printf("Resale Value: %.2lf\n", Resale_price[pos]);

        if(bookSold[pos] == 1)
            printf("Status: Sold\n");
        else
            printf("Status: Not Sold\n");
    }
    else
        printf("\nBook not found!\n");
}

void shop_rules(void)
{
    printf("\n========== SHOP RULES ==========\n");
    printf("1. Every book has its own code.\n");
    printf("2. Book age affects its price.\n");
    printf("3. Condition affects resale value.\n");
    printf("4. Sold books are removed from unsold stock.\n");
    printf("5. Maximum 100 books can be stored.\n");
}

void delete_book(void)
{
    int key, pos, found, i;

    printf("\nEnter book code to delete: ");
    scanf("%d", &key);

    search_book(key, &pos, &found);

    if(found == 0)
    {
        printf("\nBook not found!\n");
        return;
    }

    for(i = pos; i < totalBooks - 1; i++)
    {
        Book_Code[i] = Book_Code[i + 1];
        strcpy(Book_Name[i], Book_Name[i + 1]);
        age[i] = age[i + 1];
        Original_price[i] = Original_price[i + 1];
        Condition_factor[i] = Condition_factor[i + 1];
        Price_after_age[i] = Price_after_age[i + 1];
        Resale_price[i] = Resale_price[i + 1];
        bookSold[i] = bookSold[i + 1];
    }

    totalBooks--;

    printf("\nBook deleted successfully!\n");

    save_to_file();
}

void list_books(void)/*show all books */
{
    int i;

    if(totalBooks == 0)
    {
        printf("\nNo books available!\n");
        return;
    }

    for(i = 0; i < totalBooks; i++)
        print_result(i);
}

void stock_report(void)/*stock report show(2d array)*/
{
    int report[4][2] = {0};
    int i, category;

    int soldBooks = 0, unsoldBooks = 0;
    double totalOriginalValue = 0;
    double unsoldStockValue = 0;

    for(i = 0; i < totalBooks; i++)
    {
        category = age[i] / 2;

        report[category][bookSold[i]]++;

        totalOriginalValue += Original_price[i];

        if(bookSold[i] == 1)
            soldBooks++;
        else
        {
            unsoldBooks++;
            unsoldStockValue += Resale_price[i];
        }
    }

    printf("\n========== STOCK REPORT ==========\n");

    printf("Total Books: %d\n", totalBooks);
    printf("Sold Books: %d\n", soldBooks);
    printf("Unsold Books: %d\n", unsoldBooks);

    printf("Total Original Value: %.2lf\n", totalOriginalValue);
    printf("Unsold Stock Value: %.2lf\n", unsoldStockValue);

    printf("\nAge Group\tUnsold\tSold\n");

    printf("0-1 Years\t%d\t%d\n", report[0][0], report[0][1]);
    printf("2-3 Years\t%d\t%d\n", report[1][0], report[1][1]);
    printf("4-5 Years\t%d\t%d\n", report[2][0], report[2][1]);
    printf("6-7 Years\t%d\t%d\n", report[3][0], report[3][1]);
}

void save_to_file(void)/*file handaling (show) */
{
    FILE *fp;
    int i;

    fp = fopen(FILE_NAME, "w");

    if(fp == NULL)
    {
        printf("\nFile error!\n");
        return;
    }

    for(i = 0; i < totalBooks; i++)
    {
        fprintf(fp, "%d | %s | %d | %lf | %lf | %lf | %lf | %d\n",Book_Code[i], Book_Name[i], age[i],
             Original_price[i], Condition_factor[i],Price_after_age[i], Resale_price[i], bookSold[i]);
    }

    fclose(fp);
}

void load_from_file(void)/* file handaling (Load records) */
{
    FILE *fp;

    fp = fopen(FILE_NAME, "r");

    if(fp == NULL)
        return;

    totalBooks = 0;

    while(totalBooks < MAX 
        && 
        fscanf(fp, "%d | %49[^|] | %d | %lf | %lf | %lf | %lf | %d",
                &Book_Code[totalBooks],Book_Name[totalBooks],
                 &age[totalBooks],&Original_price[totalBooks],
                 &Condition_factor[totalBooks],
                 &Price_after_age[totalBooks],
                 &Resale_price[totalBooks], &bookSold[totalBooks]) == 8
                )
    {
        totalBooks++;
    }

    fclose(fp);
}

void end(void)
{
    save_to_file();

    printf("\nThank you for using our Book Exchange!\n");
}