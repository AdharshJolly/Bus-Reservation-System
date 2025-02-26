#include "bus_reservation.h"

// Function to display the User Menu
void userMenu() {
    int choice;
    printf("\n===== User Menu =====\n");
    printf("1. Register\n");
    printf("2. Login\n");
    printf("3. Back to Main Menu\n");
    printf("Enter your choice: ");
    
    if (scanf("%d", &choice) != 1) {
    	system("cls");
        printf("\nInvalid input! Please enter a number.\n");
        while (getchar() != '\n');
        userMenu();
        return;
    }
	

    switch (choice) {
        case 1:
            system("cls");
            userRegister();
        case 2:
            userLogin();
            printf("\nPlease choose an option:\n");
            while (1) {
                printf("1. Book a Seat\n");
                printf("2. View My Bookings\n");
                printf("3. Logout\n");
                printf("Enter your choice: ");
                if (scanf("%d", &choice) != 1) {
			    	system("cls");
			        printf("\nInvalid input! Please enter a number.\n");
			        while (getchar() != '\n');
			        continue;
			    }
                
                if (choice == 3) {
                    strcpy(currentUser, "");
                    system("cls");
                    break;
                }
                
                switch (choice) {
                    case 1:
                    	system("cls");
                        bookSeat();
                        break;
                    case 2:
                    	system("cls");
                        viewBookings();
                        break;
                    default:
                        printf("Invalid choice. Please try again.\n");
                }
            }
            break;
        case 3:
        	system("cls");
            return;
        default:
            printf("Invalid choice. Please try again.\n");
    }
}


// Function to register the user to the system
void userRegister() {
    char username[MAX_LENGTH], password[MAX_LENGTH], email[MAX_LENGTH];
    printf("\nEnter Username: ");
    scanf("%s", username);

    if (isUsernameTaken(username)) {
    	system("cls");
        printf("Username already exists. Please try a different one.\n");
        userRegister();
        return;
    }

    printf("Enter Password: ");
    scanf("%s", password);
    printf("Enter Email: ");
    scanf("%s", email);

    FILE *file = fopen("users.txt", "a");
    if (file == NULL) {
        printf("Error opening users file.\n");
        return;
    }

    fprintf(file, "%s %s %s\n", username, password, email);
    fclose(file);
    strcpy(currentUser, username);
    
    system("cls");
    printf("Registration successful! You can now log in.\n\n");
}


// Function to login the user to the system
void userLogin() {
    char username[MAX_LENGTH], password[MAX_LENGTH], fileUser[MAX_LENGTH], filePass[MAX_LENGTH], fileEmail[MAX_LENGTH];
    
    if (strcmp(currentUser, ""))
    	return;
    
    printf("\nEnter Username: ");
    scanf("%s", username);
    printf("Enter Password: ");
    scanf("%s", password);

    FILE *file = fopen("users.txt", "r");
    if (file == NULL) {
        printf("Error opening users file.\n");
        return;
    }

    int found = 0;
    while (fscanf(file, "%s %s %s", fileUser, filePass, fileEmail) != EOF) {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            found = 1;
            break;
        }
    }
    fclose(file);

    if (found) {
    	system("cls");
        displayGreeting();
        strcpy(currentUser, username);
        printf("Login successful! Welcome, %s!\n", username);
    } else {
    	system("cls");
        printf("Invalid username or password. Please try again.\n");
        userLogin();
        return;
    }
}


// Check if the username is taken or not
int isUsernameTaken(const char *username) {
    char fileUser[MAX_LENGTH], filePass[MAX_LENGTH], fileEmail[MAX_LENGTH];
    FILE *file = fopen("users.txt", "r");
    if (file == NULL) {
        return 0; // File not found, assume no duplicate
    }

    while (fscanf(file, "%s %s %s", fileUser, filePass, fileEmail) != EOF) {
        if (strcmp(username, fileUser) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

