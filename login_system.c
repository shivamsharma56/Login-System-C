#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>      /* for _getch(), works on Windows */

#define MAX_USERS 10
#define CREDENTIAL_LENGTH 30

typedef struct
{
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];
} User;

User users[MAX_USERS];
int user_count = 0;

void register_user(void);
int login_user(void);          /* returns the user index, or -1 */
int find_user(const char *username);
void read_line(char *string, int size);
void input_password(char *password);
void input_credentials(char *username, char *password);

int main(void)
{
    char line[20];
    int option;
    int user_index;

    while (1)
    {
        printf("\n=========== Welcome to User Management ===================\n");
        printf("\n1. Register");
        printf("\n2. Login");
        printf("\n3. Exit");
        printf("\nSelect an option : ");

        read_line(line, sizeof(line));
        if (sscanf(line, "%d", &option) != 1)
            option = 0;

        switch (option)
        {
        case 1:
            register_user();
            break;

        case 2:
            user_index = login_user();
            if (user_index >= 0)
                printf("\nLogin Successful! Welcome, %s!\n", users[user_index].username);
            else
                printf("\nLogin failed! Incorrect username or password\n");
            break;

        case 3:
            printf("\nExiting program\n");
            return 0;

        default:
            printf("\nInvalid option! Please try again.\n");
            break;
        }
    }
}

void register_user(void)
{
    if (user_count == MAX_USERS)
    {
        printf("\nMaximum %d users are supported! No more registrations allowed!\n", MAX_USERS);
        return;
    }

    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];

    printf("\nRegister a new user");
    input_credentials(username, password);

    if (username[0] == '\0' || password[0] == '\0')
    {
        printf("\nUsername and password cannot be empty!\n");
        return;
    }

    if (find_user(username) >= 0)
    {
        printf("\nThis username is already taken!\n");
        return;
    }

    strcpy(users[user_count].username, username);
    strcpy(users[user_count].password, password);
    user_count++;

    printf("\nRegistration Successful!\n");
}

int login_user(void)
{
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];

    input_credentials(username, password);

    int i = find_user(username);
    if (i >= 0 && strcmp(password, users[i].password) == 0)
        return i;

    return -1;
}

int find_user(const char *username)
{
    for (int i = 0; i < user_count; i++)
    {
        if (strcmp(username, users[i].username) == 0)
            return i;
    }
    return -1;
}

void input_credentials(char *username, char *password)
{
    printf("\nEnter username : ");
    read_line(username, CREDENTIAL_LENGTH);

    printf("Enter password : ");
    input_password(password);
}

/* reads one line and throws away any extra characters */
void read_line(char *string, int size)
{
    if (fgets(string, size, stdin) == NULL)
        exit(0);

    size_t index = strcspn(string, "\n");

    if (string[index] == '\n')
    {
        string[index] = '\0';
    }
    else
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

/* shows * instead of the typed characters */
void input_password(char *password)
{
    int i = 0;
    int ch;

    while (1)
    {
        ch = _getch();

        if (ch == '\r')                 /* Enter */
        {
            break;
        }
        else if (ch == '\b')            /* Backspace */
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if (ch == 0 || ch == 224)  /* arrow and function keys */
        {
            _getch();
        }
        else if (ch >= 32 && ch <= 126 && i < CREDENTIAL_LENGTH - 1)
        {
            password[i++] = (char)ch;
            printf("*");
        }
    }

    password[i] = '\0';
    printf("\n");
}
