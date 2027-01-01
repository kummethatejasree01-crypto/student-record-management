#include <stdio.h>

#define MAX 500

struct Student
{
    int roll;
    char name[50];
    float percentage;
};

struct Student students[MAX];
int count = 0;
int nextRoll = 101;



void loadRecords();
void saveRecords();
void addStudent();
void displayRecords(struct Student s[], int n);
void deleteStudent();
void modifyStudent();
void sortRecords();
void reverseRecords();
void mainMenu();
void deleteMenu();
void modifyMenu();
void sortMenu();
void exitMenu();
void displayOne(struct Student s);
int searchRoll(int roll);
int searchName(char name[]);
int compareNames(char a[], char b[]);
int stringLength(char s[]);
void stringCopy(char dest[], char src[]);
void removeNewline(char s[]);
void pauseScreen();
int readInteger(char message[], int *value);
int readFloat(char message[], float *value);
int validName(char name[]);
char toLower(char ch);

int main()
{
    loadRecords();

    mainMenu();

    return 0;
}

char toLower(char ch)
{
    if(ch >= 'A' && ch <= 'Z')
        return ch + 32;

    return ch;
}


int stringLength(char s[])
{
    int i = 0;

    while(s[i] != '\0')
        i++;

    return i;
}



void stringCopy(char dest[], char src[])
{
    int i = 0;

    while(src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';
}


void removeNewline(char s[])
{
    int i = 0;

    while(s[i] != '\0')
    {
        if(s[i] == '\n')
        {
            s[i] = '\0';
            return;
        }

        i++;
    }
}

int compareNames(char a[], char b[])
{
    int i = 0;

    while(a[i] != '\0' && b[i] != '\0')
    {
        char x = toLower(a[i]);
        char y = toLower(b[i]);

        if(x != y)
            return x - y;

        i++;
    }

    return a[i] - b[i];
}



int validName(char name[])
{
    int i = 0;

    if(name[0] == '\0')
        return 0;

    while(name[i] != '\0')
    {
        if(name[i] == ' ')
            return 0;

        i++;
    }

    return 1;
}


int readInteger(char message[], int *value)
{
    char line[100];
    char extra;

    printf("%s", message);

    if(fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    if(sscanf(line, " %d %c", value, &extra) != 1)
        return 0;

    return 1;
}


int readFloat(char message[], float *value)
{
    char line[100];
    char extra;

    printf("%s", message);

    if(fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    if(sscanf(line, " %f %c", value, &extra) != 1)
        return 0;

    return 1;
}


void loadRecords()
{
    FILE *fp;

    fp = fopen("student.txt", "r");

    if(fp == NULL)
    {
        printf("\nNew database will be created after saving.\n");
        return;
    }

    count = 0;
    nextRoll = 101;

    while(count < MAX)
    {
        struct Student temp;

        if(fscanf(fp, "%d %49s %f",
                  &temp.roll,
                  temp.name,
                  &temp.percentage) != 3)
            break;

        students[count] = temp;

        if(temp.roll >= nextRoll)
            nextRoll = temp.roll + 1;

        count++;
    }

    fclose(fp);

    printf("\nRecords loaded successfully!\n");
    printf("Total records: %d\n", count);
}


void saveRecords()
{
    FILE *fp;
    int i;

    fp = fopen("student.txt", "w");

    if(fp == NULL)
    {
        printf("\nUnable to open file!\n");
        return;
    }

    for(i = 0; i < count; i++)
    {
        fprintf(fp, "%d %s %.2f\n",
                students[i].roll,
                students[i].name,
                students[i].percentage);
    }

    fclose(fp);

    printf("\nRecords saved successfully.\n");
}


void addStudent()
{
    char choice;
    float percentage;
    char name[50];

    do
    {
        if(count >= MAX)
        {
            printf("\nMaximum record limit reached!\n");
            return;
        }

        printf("\nGenerated Roll Number: %d\n", nextRoll);

        while(1)
        {
            printf("Enter Student Name: ");

            if(fgets(name, sizeof(name), stdin) == NULL)
                return;

            removeNewline(name);

            if(validName(name))
                break;

            printf("Invalid name! Empty names and spaces are not allowed.\n");
        }

        while(1)
        {
            if(!readFloat("Enter Percentage: ", &percentage))
            {
                printf("Invalid input! Enter a number.\n");
                continue;
            }

            if(percentage >= 0 && percentage <= 100)
                break;

            printf("Percentage must be between 0 and 100.\n");
        }

        students[count].roll = nextRoll;
        stringCopy(students[count].name, name);
        students[count].percentage = percentage;

        count++;
        nextRoll++;

        printf("\nStudent added successfully!\n");

        printf("Do you want to add more (Y/N)? ");
        scanf(" %c", &choice);

        while(getchar() != '\n');

    }while(toLower(choice) == 'y');
}



void displayOne(struct Student s)
{
    printf("\n----------------------------------------\n");
    printf("Roll Number : %d\n", s.roll);
    printf("Name        : %s\n", s.name);
    printf("Percentage  : %.2f%%\n", s.percentage);
    printf("----------------------------------------\n");
}


void displayRecords(struct Student s[], int n)
{
    int i;

    if(n == 0)
    {
        printf("\nNo Records Available!\n");
        return;
    }

    printf("\n========================================================\n");
    printf("| Roll No | Student Name              | Percentage     |\n");
    printf("========================================================\n");

    for(i = 0; i < n; i++)
    {
        printf("| %-7d | %-25s | %10.2f%%   |\n",
               s[i].roll,
               s[i].name,
               s[i].percentage);
    }

    printf("========================================================\n");
    printf("Total Records: %d\n", n);
}



int searchRoll(int roll)
{
    int i;

    for(i = 0; i < count; i++)
    {
        if(students[i].roll == roll)
            return i;
    }

    return -1;
}


int searchName(char name[])
{
    int i;

    for(i = 0; i < count; i++)
    {
        if(compareNames(students[i].name, name) == 0)
            return i;
    }

    return -1;
}


void deleteMenu()
{
    char choice;
    char confirm;
    char name[50];
    int roll, index;

    while(1)
    {
        printf("\n******** DELETE STUDENT RECORD ********\n");
        printf("[R] Delete by Roll Number\n");
        printf("[N] Delete by Student Name\n");
        printf("[B] Back to Main Menu\n");
        printf("Enter Choice: ");

        scanf(" %c", &choice);
        while(getchar() != '\n');

        choice = toLower(choice);

        if(choice == 'b')
            return;

        if(choice == 'r')
        {
            if(!readInteger("Enter Roll Number: ", &roll))
            {
                printf("Invalid roll number!\n");
                continue;
            }

            index = searchRoll(roll);
        }
        else if(choice == 'n')
        {
            printf("Enter Student Name: ");
            fgets(name, sizeof(name), stdin);
            removeNewline(name);

            index = searchName(name);
        }
        else
        {
            printf("Invalid Choice!\n");
            continue;
        }

        if(index == -1)
        {
            printf("\nRecord Not Found!\n");
            continue;
        }

        displayOne(students[index]);

        printf("Delete this record? (Y/N): ");
        scanf(" %c", &confirm);
        while(getchar() != '\n');

        if(toLower(confirm) == 'y')
        {
            int i;

            for(i = index; i < count - 1; i++)
                students[i] = students[i + 1];

            count--;

            printf("\nRecord deleted successfully!\n");
        }
        else
        {
            printf("\nDeletion cancelled!\n");
        }

        return;
    }
}

void modifyMenu()
{
    char choice, confirm;
    char name[50];
    float percentage;
    int roll, index;

    printf("\n******** MODIFY STUDENT RECORD ********\n");
    printf("[R] Search by Roll Number\n");
    printf("[N] Search by Student Name\n");
    printf("[B] Back to Main Menu\n");
    printf("Enter Choice: ");

    scanf(" %c", &choice);
    while(getchar() != '\n');

    choice = toLower(choice);

    if(choice == 'b')
        return;

    if(choice == 'r')
    {
        if(!readInteger("Enter Roll Number: ", &roll))
        {
            printf("Invalid roll number!\n");
            return;
        }

        index = searchRoll(roll);
    }
    else if(choice == 'n')
    {
        printf("Enter Student Name: ");
        fgets(name, sizeof(name), stdin);
        removeNewline(name);

        index = searchName(name);
    }
    else
    {
        printf("Invalid Choice!\n");
        return;
    }

    if(index == -1)
    {
        printf("\nRecord Not Found!\n");
        return;
    }

    displayOne(students[index]);

    printf("\n******** MODIFY OPTIONS ********\n");
    printf("[N] Modify Student Name\n");
    printf("[P] Modify Percentage\n");
    printf("[B] Back\n");
    printf("Enter Choice: ");

    scanf(" %c", &choice);
    while(getchar() != '\n');

    choice = toLower(choice);

    if(choice == 'b')
        return;

    if(choice == 'n')
    {
        while(1)
        {
            printf("Enter New Name: ");
            fgets(name, sizeof(name), stdin);
            removeNewline(name);

            if(validName(name))
                break;

            printf("Invalid name!\n");
        }

        printf("Save Changes? (Y/N): ");
        scanf(" %c", &confirm);
        while(getchar() != '\n');

        if(toLower(confirm) == 'y')
        {
            stringCopy(students[index].name, name);
            printf("\nName modified successfully!\n");
        }
        else
            printf("\nModification cancelled!\n");
    }
    else if(choice == 'p')
    {
        while(1)
        {
            if(!readFloat("Enter New Percentage: ", &percentage))
            {
                printf("Invalid input!\n");
                continue;
            }

            if(percentage >= 0 && percentage <= 100)
                break;

            printf("Percentage must be between 0 and 100.\n");
        }

        printf("Save Changes? (Y/N): ");
        scanf(" %c", &confirm);
        while(getchar() != '\n');

        if(toLower(confirm) == 'y')
        {
            students[index].percentage = percentage;
            printf("\nPercentage modified successfully!\n");
        }
        else
            printf("\nModification cancelled!\n");
    }
    else
        printf("\nInvalid Choice!\n");
}


void sortMenu()
{
    struct Student temp[MAX];
    struct Student t;
    char choice;
    int i, j;

    printf("\n******** SORT STUDENT RECORDS ********\n");
    printf("[N] Sort by Student Name\n");
    printf("[P] Sort by Percentage\n");
    printf("[B] Back to Main Menu\n");
    printf("Enter Choice: ");

    scanf(" %c", &choice);
    while(getchar() != '\n');

    choice = toLower(choice);

    if(choice == 'b')
        return;

    if(choice != 'n' && choice != 'p')
    {
        printf("Invalid Choice!\n");
        return;
    }

  

    for(i = 0; i < count; i++)
        temp[i] = students[i];

   

    for(i = 0; i < count - 1; i++)
    {
        for(j = 0; j < count - i - 1; j++)
        {
            int swap = 0;

            if(choice == 'n')
            {
                if(compareNames(temp[j].name,
                                temp[j + 1].name) > 0)
                    swap = 1;
            }
            else
            {
                if(temp[j].percentage <
                   temp[j + 1].percentage)
                    swap = 1;
            }

            if(swap)
            {
                t = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = t;
            }
        }
    }

    displayRecords(temp, count);
}


void reverseRecords()
{
    struct Student temp[MAX];
    int i;

    for(i = 0; i < count; i++)
        temp[i] = students[count - 1 - i];

    displayRecords(temp, count);
}


void exitMenu()
{
    char choice;

    while(1)
    {
        printf("\n******** EXIT CONFIRMATION ********\n");
        printf("[S] Save Changes and Exit\n");
        printf("[E] Exit Without Saving\n");
        printf("[C] Cancel\n");
        printf("Enter Choice: ");

        scanf(" %c", &choice);
        while(getchar() != '\n');

        choice = toLower(choice);

        if(choice == 's')
        {
            saveRecords();
            printf("\nThank you for using Student Record System!\n");
            exit(0);
        }
        else if(choice == 'e')
        {
            printf("\nExiting without saving changes!\n");
            exit(0);
        }
        else if(choice == 'c')
        {
            printf("\nReturning to Main Menu...\n");
            return;
        }
        else
        {
            printf("\nInvalid Choice!\n");
        }
    }
}

void pauseScreen()
{
    printf("\nPress Enter to continue...");
    getchar();
}


void mainMenu()
{
    char choice;

    while(1)
    {
        printf("\n");
        printf("***********************************************\n");
        printf("*       STUDENT RECORD MANAGEMENT SYSTEM      *\n");
        printf("***********************************************\n");
        printf("* [A] Add New Student Record                  *\n");
        printf("* [D] Delete Student Record                   *\n");
        printf("* [M] Modify Student Record                   *\n");
        printf("* [S] Show All Student Records                *\n");
        printf("* [T] Sort Student Records                    *\n");
        printf("* [R] Reverse Student Records                 *\n");
        printf("* [V] Save Records                            *\n");
        printf("* [E] Exit Program                            *\n");
        printf("***********************************************\n");

        printf("Enter Choice: ");

        scanf(" %c", &choice);
        while(getchar() != '\n');

        choice = toLower(choice);

        switch(choice)
        {
            case 'a':
                addStudent();
                break;

            case 'd':
                deleteMenu();
                break;

            case 'm':
                modifyMenu();
                break;

            case 's':
                displayRecords(students, count);
                break;

            case 't':
                sortMenu();
                break;

            case 'r':
                reverseRecords();
                break;

            case 'v':
                saveRecords();
                break;

            case 'e':
                exitMenu();
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

        pauseScreen();
    }
}
