#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <string.h>

struct product
{
    int pid;
    char name[50];
    int qty;
    float price;
    float total;
};

int main()
{
    struct product p;
    FILE *fp;
    int i, searchId, found = 0;
    float grandTotal = 0;

    clrscr();

    /* --------- WRITE 5 PRODUCTS TO FILE --------- */
    fp = fopen("product.dat", "wb"); // binary write mode
    if (fp == NULL)
    {
        printf("Cannot open file!\n");
        getch();
        return 1;
    }

    printf("Enter details of 5 products:\n");

    for (i = 0; i < 5; i++)
    {
        clrscr();
        printf("Product %d\n", i + 1);

        printf("Enter Product ID: ");
        scanf("%d", &p.pid);
        getchar(); // clear newline

        printf("Enter Product Name: ");
        fgets(p.name, sizeof(p.name), stdin); // allows spaces
        p.name[strcspn(p.name, "\n")] = 0;    // remove newline

        printf("Enter Quantity: ");
        scanf("%d", &p.qty);
        getchar();

        printf("Enter Price: ");
        scanf("%f", &p.price);
        getchar();

        p.total = p.qty * p.price;

        fwrite(&p, sizeof(p), 1, fp);
    }

    fclose(fp);

    /* --------- READ & DISPLAY PRODUCTS --------- */
    fp = fopen("product.dat", "rb");
    if (fp == NULL)
    {
        printf("Cannot open file!\n");
        getch();
        return 1;
    }

    clrscr();
    printf("PRODUCT DETAILS (TABULAR FORM)\n");
    printf("-----------------------------------------------------------\n");
    printf("ID\tName\t\t\tQty\tPrice\tTotal\n");
    printf("-----------------------------------------------------------\n");

    grandTotal = 0;
    while (fread(&p, sizeof(p), 1, fp))
    {
        printf("%d\t%-16s\t%d\t%.2f\t%.2f\n",
               p.pid, p.name, p.qty, p.price, p.total);
        grandTotal += p.total;
    }

    printf("-----------------------------------------------------------\n");
    printf("TOTAL BILL = %.2f\n", grandTotal);

    fclose(fp);
    getch();

    /* --------- SEARCH PRODUCT BY ID --------- */
    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);
    getchar();

    fp = fopen("product.dat", "rb");
    if (fp == NULL)
    {
        printf("Cannot open file!\n");
        getch();
        return 1;
    }

    clrscr();
    printf("SEARCH RESULT\n");
    printf("-----------------------------------------------------------\n");
    printf("ID\tName\t\t\tQty\tPrice\tTotal\n");
    printf("-----------------------------------------------------------\n");

    found = 0;
    while (fread(&p, sizeof(p), 1, fp))
    {
        if (p.pid == searchId)
        {
            printf("%d\t%-16s\t%d\t%.2f\t%.2f\n",
                   p.pid, p.name, p.qty, p.price, p.total);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Record not found\n");

    printf("-----------------------------------------------------------\n");

    fclose(fp);
    printf("\nPress any key to exit...\n");
    getch();

    return 0;
}
