#include "bus_reservation.h"

char *greetings[] = {
    "Welcome aboard!",
    "Hello, traveler!",
    "Greetings! Ready to book a ride?",
    "Hi there! Let's find you a bus!"
};

char currentUser[MAX_LENGTH] = "";


// Main Function
int main() {
    initializeFiles();
    displayMenu();
    return 0;
}


// Function to check and create necessary files if they don't exist
void initializeFiles() {
    FILE *file;
    char *filenames[] = {"users.txt", "buses.txt", "bookings.txt"};
    int i;

    for (i = 0; i < 3; i++) {
        file = fopen(filenames[i], "a");
        if (file == NULL) {
            printf("Error creating %s.\n", filenames[i]);
            exit(1);
        }
        fclose(file);
    }
}


// Function to display main menu
void displayMenu() {
    while (1) {
        int ch;
        printf("\n===== Bus Reservation System =====\n");
        printf("1. User Menu\n");
        printf("2. Admin Menu\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &ch) != 1) {
        	system("cls");
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (ch) {
            case 1:
                system("cls");
                userMenu();
                break;
            case 2:
                system("cls");
                adminLogin();
                break;
            case 3:
                system("cls");
                printf("\nThank you for using the Bus Reservation System!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}



// Function to display a random greeting
void displayGreeting() {
    int numGreetings = sizeof(greetings) / sizeof(greetings[0]);
    int randomIndex = rand() % numGreetings;
    printf("%s\n", greetings[randomIndex]);
}
