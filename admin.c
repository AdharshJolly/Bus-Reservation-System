#include "bus_reservation.h"

#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "2btche"


// Function the facilitate Admin Login
void adminLogin() {
    char username[MAX_LENGTH], password[MAX_LENGTH];
    int attempts = 3;

    while (attempts > 0) {
        printf("\n===== Admin Login =====\n");
        printf("Enter Username: ");
        scanf("%s", username);
        
        if (strcmp(username, ADMIN_USERNAME) == 0) {
        	printf("Enter Password: ");
	        scanf("%s", password);
	
	        if (strcmp(password, ADMIN_PASSWORD) == 0) {
	            printf("\nLogin successful! Welcome, Admin.\n");
	            adminMenu();
	            return;
	        } else {
	            attempts--;
	            printf("Invalid password. Attempts remaining: %d\n", attempts);
	        }
		} else {
	        attempts--;
	        printf("Invalid username. Attempts remaining: %d\n", attempts);
	    }
        
    }
	
	system("cls");
    printf("Too many failed attempts. Access denied.\n\n");
}


// Function to display the Admin Menu
void adminMenu() {
	system("cls");
    displayGreeting();
    
    int choice;
    while(1) {
    	printf("\n===== Admin Menu =====\n");
    	printf("1. View Registered Users\n");
        printf("2. View Bookings\n");
        printf("3. View Buses\n");
        printf("4. Manage Buses\n");
        printf("5. Update Seat Availability\n");
        printf("6. Logout\n");
        printf("\nEnter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
	    	system("cls");
	        printf("\nInvalid input! Please enter a number.\n");
	        while (getchar() != '\n');
	        adminMenu();
	        return;
	    }
	    
        switch (choice) {
            case 1:
                system("cls");
                viewRegisteredUsers();
                break;
            case 2:
            	system("cls");
                viewAllBookings();
                break;
            case 3:
            	system("cls");
            	viewAllBuses();
            	break;
            case 4:
                system("cls");
                manageBuses();
                break;
            case 5:
                system("cls");
                updateSeatAvailability();
                break;
            case 6:
            	system("cls");
        		return;
            default:
                printf("Invalid choice! Please enter a valid option.\n");
        }
	}
}

