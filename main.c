#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book
{
    char title[100];
    char author[100];
    int pages;
    double rating;
} Book;

Book *lib;
int n = 0;
Book ultima;
int exista_ultima = 0;

void scrie_fisier();

void scan_carte(Book *b)
{
    printf("Title: ");
    scanf(" %99[^\n]", b->title);

    printf("Author: ");
    scanf(" %99[^\n]", b->author);

    printf("Number of pages: ");
    scanf("%d", &b->pages);

    printf("Ratingul: ");
    scanf("%lf", &b->rating);
}

void print_carte(Book b)
{
    printf("Title is: %s\n", b.title);
    printf("Author is: %s\n", b.author);
    printf("Number of pages is: %d\n", b.pages);
    printf("The rating is: %.2f\n", b.rating);
}

void citeste_fisier()
{
    FILE *f = fopen("lista.txt", "r");
    n = 0;

    if (f == NULL)
        return;

    while (n < 100 &&
           fscanf(f, " %99[^\n] %99[^\n] %d %lf",
                  lib[n].title, lib[n].author,
                  &lib[n].pages, &lib[n].rating) == 4)
        n++;

    fclose(f);
}

void citeste_carte()
{
    scan_carte(&ultima);
    exista_ultima = 1;

    printf("\nYou read the book:\n");
    print_carte(ultima);
}

void adauga()
{
    citeste_fisier();

    if (n >= 100)
    {
        printf("The list is full.\n");
        return;
    }

    scan_carte(&lib[n]);
    ultima = lib[n];
    exista_ultima = 1;

    n++;
    scrie_fisier();

    printf("The book has been added.\n");
}

void afiseaza()
{
    FILE *f = fopen("lista.txt", "r");

    if (f == NULL)
    {
        printf("The list is empty.\n");
        return;
    }

    Book b;
    int i = 0;

    while (fscanf(f, " %99[^\n] %99[^\n] %d %lf",
                  b.title, b.author, &b.pages, &b.rating) == 4)
    {
        printf("\nBook %d\n", i + 1);
        print_carte(b);
        i++;
    }

    if (i == 0)
        printf("The list is empty.\n");

    fclose(f);
}

void filtreaza()
{
    citeste_fisier();

    double min;
    int gasit = 0;

    printf("Minimal rating: ");
    scanf("%lf", &min);

    for (int i = 0; i < n; i++)
        if (lib[i].rating >= min)
        {
            print_carte(lib[i]);
            gasit = 1;
        }

    if (gasit == 0)
        printf("No book found.\n");
}

void sorteaza()
{
    citeste_fisier();

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (strcmp(lib[j].title, lib[j + 1].title) > 0)
            {
                Book aux = lib[j];
                lib[j] = lib[j + 1];
                lib[j + 1] = aux;
            }

    scrie_fisier();

    printf("The list has been sorted by rating:\n");
    afiseaza();
}

void sterge()
{
    citeste_fisier();

    int k;

    printf("Number of the book you want to delete: ");
    scanf("%d", &k);

    if (k < 1  k > n)
    {
        printf("Invalid number.\n");
        return;
    }

    for (int i = k - 1; i < n - 1; i++)
        lib[i] = lib[i + 1];

    n--;
    scrie_fisier();

    printf("Book has been deleted.\n");
}

void modifica()
{
    citeste_fisier();

    int k;

    printf("The number of the book you want to modify: ");
    scanf("%d", &k);

    if (k < 1  k > n)
    {
        printf("Invalid number.\n");
        return;
    }

    scan_carte(&lib[k - 1]);
    scrie_fisier();

    printf("Book has been modified.\n");
}

void scrie_fisier()
{
    FILE *f = fopen("lista.txt", "w");

    if (f == NULL)
    {
        printf("Can't open this file\n");
        return;
    }

    for (int i = 0; i < n; i++)
        fprintf(f, "%s\n%s\n%d\n%.2f\n",
                lib[i].title, lib[i].author,
                lib[i].pages, lib[i].rating);

    fclose(f);
}

int main()
{
    int d;

    lib = malloc(100 * sizeof(Book));

    if (lib == NULL)
    {
        printf("Insuficient memory.\n");
        return 1;
    }
do
    {
        printf("\nWelcome to your digital library? What do you want to do?\n");
        printf("1. Read a new book from the keyboard\n");
        printf("2. Add a book to the read-list\n");
        printf("3. Show the book you already read\n");
        printf("4. Filter by rating\n");
        printf("5. Sort alphabetically\n");
        printf("6. Delete a book\n");
        printf("7. Modify a book\n");
        printf("8. Save in the file\n");
        printf("9. See your last read book\n");
        printf("0. Leave\n\nChoose option: ");

        scanf("%d", &d);

        switch (d)
        {
            case 1:
                citeste_carte(); break;

            case 2:
                adauga(); break;

            case 3:
                afiseaza(); break;

            case 4:
                filtreaza(); break;

            case 5:
                sorteaza(); break;

            case 6:
                sterge(); break;

            case 7:
                modifica(); break;

            case 8:
                citeste_fisier();
                scrie_fisier();
                printf("Salvat in lista.txt\n");
                break;

            case 9:
                if (exista_ultima == 1)
                {
                    printf("\nLast read book:\n");
                    print_carte(ultima);
                }
                else
                    printf("You didn't read a new book.\n");
                break;

            case 0:
                printf("Byeeeeeeee!\n");
                break;

            default:
                printf("Invalid option.\n");
        }

    } while (d != 0);

    free(lib);

    return 0;
}