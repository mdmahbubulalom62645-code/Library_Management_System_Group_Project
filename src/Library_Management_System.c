
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_MEMBERS 100
#define MAX_BORROWS 500

struct Book{
    int id;
    char title[50];
    char author[50];
    int quantity;
};

struct Member{
    int id;
    char name[50];
    char phone[20];
};

struct Borrow{
    int memberId;
    int bookId;
};

struct Book books[MAX_BOOKS];
struct Member members[MAX_MEMBERS];
struct Borrow borrows[MAX_BORROWS];

int bookCount = 0;
int memberCount = 0;
int borrowCount = 0;

void loadData();
void saveData();

int librarianLogin()
{
    char username[20];
    char password[20];

    printf("\nUsername: ");
    scanf("%s", username);

    printf("Password: ");
    scanf("%s", password);

    if(strcmp(username,"admin")==0 &&
       strcmp(password,"1234")==0)
    {
        printf("Login Successful!\n");
        return 1;
    }

    printf("Invalid Username or Password!\n");
    return 0;
}

void addBook()
{
    printf("\nBook ID: ");
    scanf("%d",&books[bookCount].id);

    printf("Title: ");
    scanf(" %[^\n]",books[bookCount].title);

    printf("Author: ");
    scanf(" %[^\n]",books[bookCount].author);

    printf("Quantity: ");
    scanf("%d",&books[bookCount].quantity);

    bookCount++;
    printf("Book Added Successfully!\n");
}

void updateBook()
{
    int id,i;
    printf("Enter Book ID: ");
    scanf("%d",&id);

    for(i=0;i<bookCount;i++)
    {
        if(books[i].id==id)
        {
            printf("New Title: ");
            scanf(" %[^\n]",books[i].title);

            printf("New Author: ");
            scanf(" %[^\n]",books[i].author);

            printf("New Quantity: ");
            scanf("%d",&books[i].quantity);

            printf("Book Updated Successfully!\n");
            return;
        }
    }

    printf("Book Not Found!\n");
}

void deleteBook()
{
    int id,i,j;
    printf("Enter Book ID: ");
    scanf("%d",&id);

    for(i=0;i<bookCount;i++)
    {
        if(books[i].id==id)
        {
            for(j=i;j<bookCount-1;j++)
            {
                books[j]=books[j+1];
            }

            bookCount--;
            printf("Book Deleted Successfully!\n");
            return;
        }
    }

    printf("Book Not Found!\n");
}

void viewBooks()
{
    int i;

    if(bookCount==0)
    {
        printf("\nNo Books Available!\n");
        return;
    }

    printf("\n===== BOOK LIST =====\n");

    for(i=0;i<bookCount;i++)
    {
        printf("\nBook ID  : %d",books[i].id);
        printf("\nTitle    : %s",books[i].title);
        printf("\nAuthor   : %s",books[i].author);
        printf("\nQuantity : %d\n",books[i].quantity);
    }
}

void viewBookAvailability()
{
    int i;

    printf("\n===== BOOK AVAILABILITY =====\n");

    for(i=0;i<bookCount;i++)
    {
        printf("\nID: %d | %s | Available: %d\n",
               books[i].id,
               books[i].title,
               books[i].quantity);
    }
}

void registerMember()
{
    printf("\nMember ID: ");
    scanf("%d",&members[memberCount].id);

    printf("Name: ");
    scanf(" %[^\n]",members[memberCount].name);

    printf("Phone: ");
    scanf(" %[^\n]",members[memberCount].phone);

    memberCount++;

    printf("Member Registered Successfully!\n");
}

void updateMember()
{
    int id,i;

    printf("Enter Member ID: ");
    scanf("%d",&id);

    for(i=0;i<memberCount;i++)
    {
        if(members[i].id==id)
        {
            printf("New Name: ");
            scanf(" %[^\n]",members[i].name);

            printf("New Phone: ");
            scanf(" %[^\n]",members[i].phone);

            printf("Member Updated Successfully!\n");
            return;
        }
    }

    printf("Member Not Found!\n");
}

void viewMembers()
{
    int i;

    if(memberCount==0)
    {
        printf("No Members Found!\n");
        return;
    }

    printf("\n===== MEMBER LIST =====\n");

    for(i=0;i<memberCount;i++)
    {
        printf("\nMember ID : %d",members[i].id);
        printf("\nName      : %s",members[i].name);
        printf("\nPhone     : %s\n",members[i].phone);
    }
}

void viewProfile()
{
    int id,i;

    printf("Enter Your Member ID: ");
    scanf("%d",&id);

    for(i=0;i<memberCount;i++)
    {
        if(members[i].id==id)
        {
            printf("\n===== MY PROFILE =====\n");
            printf("ID    : %d\n",members[i].id);
            printf("Name  : %s\n",members[i].name);
            printf("Phone : %s\n",members[i].phone);
            return;
        }
    }

    printf("Member Not Found!\n");
}

void issueBook()
{
    int memberId,bookId;
    int i;

    printf("Member ID: ");
    scanf("%d",&memberId);

    printf("Book ID: ");
    scanf("%d",&bookId);

    for(i=0;i<bookCount;i++)
    {
        if(books[i].id==bookId)
        {
            if(books[i].quantity<=0)
            {
                printf("Book Out Of Stock!\n");
                return;
            }

            books[i].quantity--;

            borrows[borrowCount].memberId=memberId;
            borrows[borrowCount].bookId=bookId;

            borrowCount++;

            printf("Book Issued Successfully!\n");
            return;
        }
    }

    printf("Book Not Found!\n");
}

void borrowedBooks()
{
    int memberId;
    int i,found=0;

    printf("Enter Member ID: ");
    scanf("%d",&memberId);

    printf("\n===== BORROWED BOOKS =====\n");

    for(i=0;i<borrowCount;i++)
    {
        if(borrows[i].memberId==memberId)
        {
            printf("Book ID : %d\n",borrows[i].bookId);
            found=1;
        }
    }

    if(!found)
        printf("No Borrowed Books.\n");
}

void returnBook()
{
    int memberId,bookId;
    int i,j;

    printf("Member ID: ");
    scanf("%d",&memberId);

    printf("Book ID: ");
    scanf("%d",&bookId);

    for(i=0;i<borrowCount;i++)
    {
        if(borrows[i].memberId==memberId &&
           borrows[i].bookId==bookId)
        {
            for(j=0;j<bookCount;j++)
            {
                if(books[j].id==bookId)
                {
                    books[j].quantity++;
                    break;
                }
            }

            for(j=i;j<borrowCount-1;j++)
            {
                borrows[j]=borrows[j+1];
            }

            borrowCount--;

            printf("Book Returned Successfully!\n");
            return;
        }
    }

    printf("Borrow Record Not Found!\n");
}

void fineCalculation()
{
    int days;

    printf("Late Days: ");
    scanf("%d",&days);

    printf("Fine = %d Taka\n",days*5);
}

void librarianMenu()
{
    int choice;

    do{
        printf("\n\n===== LIBRARIAN MENU =====\n");
        printf("1. Add Book\n");
        printf("2. Update Book\n");
        printf("3. Delete Book\n");
        printf("4. View Books\n");
        printf("5. View Books Quantity\n");
        printf("6. Register Member\n");
        printf("7. Update Member\n");
        printf("8. View Member Details\n");
        printf("9. Issue Book\n");
        printf("10. Logout\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1: addBook(); break;
            case 2: updateBook(); break;
            case 3: deleteBook(); break;
            case 4: viewBooks(); break;
            case 5: viewBookAvailability(); break;
            case 6: registerMember(); break;
            case 7: updateMember(); break;
            case 8: viewMembers(); break;
            case 9: issueBook(); break;
        }

        saveData();

    }while(choice!=10);
}

void memberMenu()
{
    int choice;

    do{
        printf("\n\n===== MEMBER MENU =====\n");
        printf("1. View Books\n");
        printf("2. View Books Availability\n");
        printf("3. Borrowed Books\n");
        printf("4. Return Book\n");
        printf("5. View My Profile\n");
        printf("6. Fine Calculation\n");
        printf("7. Logout\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1: viewBooks(); break;
            case 2: viewBookAvailability(); break;
            case 3: borrowedBooks(); break;
            case 4: returnBook(); break;
            case 5: viewProfile(); break;
            case 6: fineCalculation(); break;
        }

        saveData();

    }while(choice!=7);
}

int main()
{
    int choice;

    loadData();

    do{
        printf("\n\n====== LIBRARY MANAGEMENT SYSTEM ======\n");
        printf("1. Librarian Login\n");
        printf("2. Member\n");
        printf("3. Exit\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                if(librarianLogin())
                    librarianMenu();
                break;

            case 2:
                memberMenu();
                break;

            case 3:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    }while(choice!=3);

    saveData();

    return 0;
}

void loadData()
{
    FILE *fp;

    fp = fopen("books.dat", "rb");

    if(fp != NULL)
    {
        fread(&bookCount, sizeof(int), 1, fp);

        if(bookCount > 0 && bookCount <= MAX_BOOKS)
            fread(books, sizeof(struct Book), bookCount, fp);
        else
            bookCount = 0;

        fclose(fp);
    }

    fp = fopen("members.dat", "rb");

    if(fp != NULL)
    {
        fread(&memberCount, sizeof(int), 1, fp);

        if(memberCount > 0 && memberCount <= MAX_MEMBERS)
            fread(members, sizeof(struct Member), memberCount, fp);
        else
            memberCount = 0;

        fclose(fp);
    }

    fp = fopen("borrows.dat", "rb");

    if(fp != NULL)
    {
        fread(&borrowCount, sizeof(int), 1, fp);

        if(borrowCount > 0 && borrowCount <= MAX_BORROWS)
            fread(borrows, sizeof(struct Borrow), borrowCount, fp);
        else
            borrowCount = 0;

        fclose(fp);
    }
}

void saveData()
{
    FILE *fp;

    fp = fopen("books.dat", "wb");

    if(fp != NULL)
    {
        fwrite(&bookCount, sizeof(int), 1, fp);
        fwrite(books, sizeof(struct Book), bookCount, fp);

        fclose(fp);
    }

    fp = fopen("members.dat", "wb");

    if(fp != NULL)
    {
        fwrite(&memberCount, sizeof(int), 1, fp);
        fwrite(members, sizeof(struct Member), memberCount, fp);

        fclose(fp);
    }

    fp = fopen("borrows.dat", "wb");

    if(fp != NULL)
    {
        fwrite(&borrowCount, sizeof(int), 1, fp);
        fwrite(borrows, sizeof(struct Borrow), borrowCount, fp);

        fclose(fp);
    }
}
