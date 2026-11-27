#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

struct book
{
    int code;
    char name[100];
    char author[50];
    char genre[50];
    int quantity;
};

struct issue
{
    long long sap;
    int code;
    long long issueTime;
};

struct book b[200];
int count = 0;

void loadBooks()
{
    FILE *fp = fopen("books.txt", "r");

    if(fp == NULL)
        return;

    count = 0;

    while(count < 200 &&
          fscanf(fp, " | %d | %99[^|] | %49[^|] | %49[^|] | %d |",
                 &b[count].code, b[count].name, b[count].author,
                 b[count].genre, &b[count].quantity) == 5)
    {
        count++;
    }

    fclose(fp);
}

int saveBooks()
{
    FILE *fp = fopen("books.txt", "w");

    if(fp == NULL)
        return 0;

    for(int i = 0; i < count; i++)
    {
        if(fprintf(fp, "| %d | %s | %s | %s | %d |\n",
                   b[i].code, b[i].name, b[i].author,
                   b[i].genre, b[i].quantity) < 0)
        {
            fclose(fp);
            return 0;
        }
    }

    if(fclose(fp) != 0)
        return 0;

    return 1;
}

int findBook(int code)
{
    for(int i = 0; i < count; i++)
    {
        if(b[i].code == code)
            return i;
    }

    return -1;
}

int isBanned(long long sap)
{
    FILE *fp = fopen("banned.txt", "r");
    long long id;

    if(fp == NULL)
        return 0;

    while(fscanf(fp, "%lld", &id) == 1)
    {
        if(id == sap)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void banStudent(long long sap)
{
    FILE *fp = fopen("banned.txt", "a");

    if(fp == NULL)
    {
        printf("\nUnable to update banned list.");
        return;
    }

    if(fprintf(fp, "%lld\n", sap) < 0)
    {
        fclose(fp);
        printf("\nUnable to update banned list.");
        return;
    }

    if(fclose(fp) != 0)
    {
        printf("\nUnable to update banned list.");
        return;
    }

    printf("\nThis SAP ID has been permanently banned.");
}

int findIssue(long long sap, int code, struct issue *found)
{
    FILE *fp = fopen("active_issues.txt", "r");
    struct issue temp;

    if(fp == NULL)
        return 0;

    while(fscanf(fp, "%lld %d %lld",
                 &temp.sap, &temp.code, &temp.issueTime) == 3)
    {
        if(temp.sap == sap && temp.code == code)
        {
            *found = temp;
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void logTransaction(long long sap, int code, char action[])
{
    FILE *fp = fopen("transactions.txt", "a");
    time_t now = time(NULL);

    if(fp == NULL)
        return;

    fprintf(fp, "%lld %d %s %lld\n",
            sap, code, action, (long long)now);

    fclose(fp);
}

void addbook()
{
    struct book temp;
    int code;

    if(count == 200)
    {
        printf("\nLibrary is full.");
        return;
    }

    do
    {
        code = rand() % 900 + 100;
    }
    while(findBook(code) != -1);

    temp.code = code;

    printf("\nEnter book name: ");
    scanf(" %99[^\n]", temp.name);

    printf("Enter author name: ");
    scanf(" %49[^\n]", temp.author);

    printf("Enter genre: ");
    scanf(" %49[^\n]", temp.genre);

    printf("Enter quantity (0-20): ");
    scanf("%d", &temp.quantity);

    if(temp.quantity < 0 || temp.quantity > 20)
    {
        printf("\nInvalid quantity.");
        return;
    }

    b[count] = temp;
    count++;

    if(saveBooks() == 0)
    {
        count--;
        printf("\nUnable to save book.");
        return;
    }

    printf("\nBook added successfully!");
    printf("\nBook code: %d", code);
}

void deletebook()
{
    int code, pos;
    FILE *fp;
    struct issue temp;
    struct book removed;

    printf("\nEnter book code to delete: ");
    scanf("%d", &code);

    pos = findBook(code);

    if(pos == -1)
    {
        printf("\nBook not found.");
        return;
    }

    fp = fopen("active_issues.txt", "r");

    if(fp == NULL)
    {
        printf("\nUnable to check issued books.");
        return;
    }

    while(fscanf(fp, "%lld %d %lld",
                 &temp.sap, &temp.code, &temp.issueTime) == 3)
    {
        if(temp.code == code)
        {
            fclose(fp);
            printf("\nCannot delete. This book is currently issued.");
            return;
        }
    }

    fclose(fp);

    removed = b[pos];

    for(int i = pos; i < count - 1; i++)
        b[i] = b[i + 1];

    count--;

    if(saveBooks() == 0)
    {
        for(int i = count; i > pos; i--)
            b[i] = b[i - 1];

        b[pos] = removed;
        count++;

        printf("\nUnable to save changes.");
        return;
    }

    printf("\nBook deleted successfully!");
}

void updateQuantity()
{
    int code, choice, pos;

    printf("\nEnter book code: ");
    scanf("%d", &code);

    pos = findBook(code);

    if(pos == -1)
    {
        printf("\nBook not found.");
        return;
    }

    printf("\n1. Increase quantity");
    printf("\n2. Decrease quantity");
    printf("\nEnter choice: ");
    scanf("%d", &choice);

    if(choice == 1)
    {
        if(b[pos].quantity >= 20)
            printf("\nMaximum quantity is 20.");
        else
        {
            b[pos].quantity++;

            if(saveBooks() == 0)
            {
                b[pos].quantity--;
                printf("\nUnable to save changes.");
            }
            else
                printf("\nQuantity increased.");
        }
    }
    else if(choice == 2)
    {
        if(b[pos].quantity <= 0)
            printf("\nQuantity cannot be negative.");
        else
        {
            b[pos].quantity--;

            if(saveBooks() == 0)
            {
                b[pos].quantity++;
                printf("\nUnable to save changes.");
            }
            else
                printf("\nQuantity decreased.");
        }
    }
    else
        printf("\nInvalid choice.");
}

void admin()
{
    char id[30], password[30];
    int choice;

    printf("\nEnter admin ID: ");
    scanf(" %29[^\n]", id);

    printf("Enter password: ");
    scanf(" %29[^\n]", password);

    if(strcmp(id, "Admin123") == 0 &&
       strcmp(password, "123") == 0)
    {
        do
        {
            printf("\n\n--- ADMIN MENU ---");
            printf("\n1. Add book");
            printf("\n2. Delete book");
            printf("\n3. Update quantity");
            printf("\n4. Exit");
            printf("\nEnter choice: ");
            scanf("%d", &choice);

            if(choice == 1)
                addbook();
            else if(choice == 2)
                deletebook();
            else if(choice == 3)
                updateQuantity();
            else if(choice != 4)
                printf("\nInvalid choice.");

        } while(choice != 4);
    }
    else
        printf("\nIncorrect admin credentials.");
}

void display()
{
    if(count == 0)
    {
        printf("\nNo books available.");
        return;
    }

    for(int i = 0; i < count; i++)
    {
        printf("\n\nBook code: %d", b[i].code);
        printf("\nName: %s", b[i].name);
        printf("\nAuthor: %s", b[i].author);
        printf("\nGenre: %s", b[i].genre);
        printf("\nQuantity: %d", b[i].quantity);
    }
}

void searchBook()
{
    char name[100];
    int found = 0;

    printf("\nEnter book name to search: ");
    scanf(" %99[^\n]", name);

    for(int i = 0; i < count; i++)
    {
        if(strstr(b[i].name, name) != NULL)
        {
            printf("\n\nBook code: %d", b[i].code);
            printf("\nName: %s", b[i].name);
            printf("\nAuthor: %s", b[i].author);
            printf("\nGenre: %s", b[i].genre);
            printf("\nQuantity: %d", b[i].quantity);

            found = 1;
        }
    }

    if(found == 0)
        printf("\nBook not found.");
}

void issuebook(long long sap)
{
    int code, pos;
    struct issue temp;
    FILE *fp;
    time_t now;

    if(isBanned(sap))
    {
        printf("\nYou are permanently banned from issuing books.");
        return;
    }

    printf("\nEnter book code: ");
    scanf("%d", &code);

    pos = findBook(code);

    if(pos == -1)
    {
        printf("\nBook not found.");
        return;
    }

    if(b[pos].quantity <= 0)
    {
        printf("\nBook not available.");
        return;
    }

    if(findIssue(sap, code, &temp))
    {
        printf("\nYou have already issued this book.");
        return;
    }

    b[pos].quantity--;

    if(saveBooks() == 0)
    {
        b[pos].quantity++;
        printf("\nUnable to save changes.");
        return;
    }

    fp = fopen("active_issues.txt", "a");

    if(fp == NULL)
    {
        b[pos].quantity++;
        saveBooks();

        printf("\nUnable to issue book.");
        return;
    }

    now = time(NULL);

    if(fprintf(fp, "%lld %d %lld\n",
               sap, code, (long long)now) < 0)
    {
        fclose(fp);
        b[pos].quantity++;
        saveBooks();

        printf("\nUnable to issue book.");
        return;
    }

    if(fclose(fp) != 0)
    {
        printf("\nUnable to confirm issue record. Please check the active issues file.");
        return;
    }

    logTransaction(sap, code, "ISSUED");

    printf("\nBook issued successfully!");
    printf("\nYou can keep the book for 14 days.");
}

void returnbook(long long sap)
{
    int code, pos;
    struct issue temp;
    time_t now;
    long long elapsed;
    int lateDays = 0;
    int fee = 0;
    int found = 0;
    int error = 0;
    int quantityChanged = 0;
    FILE *fp, *tempFile;

    printf("\nEnter book code to return: ");
    scanf("%d", &code);

    fp = fopen("active_issues.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo active issues found.");
        return;
    }

    tempFile = fopen("temp.txt", "w");

    if(tempFile == NULL)
    {
        fclose(fp);
        printf("\nUnable to process return.");
        return;
    }

    now = time(NULL);

    while(fscanf(fp, "%lld %d %lld",
                 &temp.sap, &temp.code, &temp.issueTime) == 3)
    {
        if(temp.sap == sap && temp.code == code)
        {
            found = 1;

            elapsed = (long long)(now - temp.issueTime) / 86400;
            lateDays = (int)elapsed - 14;

            if(lateDays > 0)
            {
                if(lateDays <= 10)
                    fee = lateDays * 5;
                else
                    fee = 50 + (lateDays - 10) * 15;

                printf("\nLate days: %d", lateDays);
                printf("\nLate fee: Rs. %d", fee);
            }
            else
                printf("\nBook returned on time!");
        }
        else
        {
            if(fprintf(tempFile, "%lld %d %lld\n",
                       temp.sap, temp.code, temp.issueTime) < 0)
                error = 1;
        }
    }

    if(ferror(fp))
        error = 1;

    if(fclose(fp) != 0)
        error = 1;

    if(fclose(tempFile) != 0)
        error = 1;

    if(error == 1)
    {
        remove("temp.txt");
        printf("\nUnable to process return.");
        return;
    }

    if(found == 0)
    {
        remove("temp.txt");
        printf("\nNo such active issue found.");
        return;
    }

    pos = findBook(code);

    if(pos != -1 && b[pos].quantity < 20)
    {
        b[pos].quantity++;
        quantityChanged = 1;

        if(saveBooks() == 0)
        {
            b[pos].quantity--;
            remove("temp.txt");

            printf("\nUnable to save book quantity.");
            return;
        }
    }

    remove("backup.txt");

    if(rename("active_issues.txt", "backup.txt") != 0)
    {
        if(quantityChanged == 1)
        {
            b[pos].quantity--;
            saveBooks();
        }

        remove("temp.txt");
        printf("\nUnable to process return.");
        return;
    }

    if(rename("temp.txt", "active_issues.txt") != 0)
    {
        if(rename("backup.txt", "active_issues.txt") != 0)
            printf("\nCould not restore issue records. Check backup.txt.");

        if(quantityChanged == 1)
        {
            b[pos].quantity--;
            saveBooks();
        }

        printf("\nUnable to process return.");
        return;
    }

    remove("backup.txt");

    if(lateDays > 30 && !isBanned(sap))
        banStudent(sap);

    logTransaction(sap, code, "RETURNED");

    printf("\nBook returned successfully!");
}

void checkLateFee(long long sap)
{
    FILE *fp = fopen("active_issues.txt", "r");
    struct issue temp;
    int found = 0;
    time_t now = time(NULL);
    long long elapsed;
    int lateDays, fee;

    if(fp == NULL)
    {
        printf("\nNo active issues found.");
        return;
    }

    while(fscanf(fp, "%lld %d %lld",
                 &temp.sap, &temp.code, &temp.issueTime) == 3)
    {
        if(temp.sap == sap)
        {
            found = 1;

            elapsed = (long long)(now - temp.issueTime) / 86400;
            lateDays = (int)elapsed - 14;

            if(lateDays > 0)
            {
                if(lateDays <= 10)
                    fee = lateDays * 5;
                else
                    fee = 50 + (lateDays - 10) * 15;

                printf("\nBook code: %d", temp.code);
                printf("\nLate days: %d", lateDays);
                printf("\nLate fee: Rs. %d", fee);

                if(lateDays > 30 && !isBanned(sap))
                    banStudent(sap);
            }
            else
            {
                printf("\nBook code: %d", temp.code);
                printf("\nNo late fee.");
            }
        }
    }

    fclose(fp);

    if(found == 0)
        printf("\nYou have no active issues.");
}

void student()
{
    long long sap;
    int choice;

    printf("\nEnter your SAP ID: ");
    scanf("%lld", &sap);

    if(sap < 590000000 || sap > 590099999)
    {
        printf("\nInvalid SAP ID.");
        return;
    }

    do
    {
        printf("\n\n--- STUDENT MENU ---");
        printf("\n1. Display books");
        printf("\n2. Search book");
        printf("\n3. Issue book");
        printf("\n4. Return book");
        printf("\n5. Check late fee");
        printf("\n6. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if(choice == 1)
            display();
        else if(choice == 2)
            searchBook();
        else if(choice == 3)
            issuebook(sap);
        else if(choice == 4)
            returnbook(sap);
        else if(choice == 5)
            checkLateFee(sap);
        else if(choice != 6)
            printf("\nInvalid choice.");

    } while(choice != 6);
}

int main()
{
    int choice;
    FILE *fp;

    srand(time(NULL));

    loadBooks();

    fp = fopen("active_issues.txt", "a");
    if(fp != NULL)
        fclose(fp);

    fp = fopen("banned.txt", "a");
    if(fp != NULL)
        fclose(fp);

    fp = fopen("transactions.txt", "a");
    if(fp != NULL)
        fclose(fp);

    do
    {
        printf("\n\n===== LIBRARY MANAGEMENT SYSTEM =====");
        printf("\n1. Admin");
        printf("\n2. Student");
        printf("\n3. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if(choice == 1)
            admin();
        else if(choice == 2)
            student();
        else if(choice != 3)
            printf("\nInvalid choice.");

    } while(choice != 3);

    return 0;
}