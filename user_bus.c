#include "bus_reservation.h"

// Function to start the booking process
void bookSeat() {
    char source[MAX_LENGTH], destination[MAX_LENGTH], busNumber[MAX_LENGTH], passengerName[MAX_LENGTH];
    int seatNumber, age;
    
    if (strlen(currentUser) == 0) {
        printf("You must be logged in to book a seat.\n");
        return;
    }
    
    printf("\n=== Book a Seat ===\n");
    
    printf("Enter Source: ");
    scanf("%s", source);
    printf("Enter Destination: ");
    scanf("%s", destination);
    
    if (searchBuses(strlwr(source), strlwr(destination)) == 0) 
        return;
    
    printf("Enter the Bus Number you want to book: ");
    scanf("%s", busNumber);
    
    if (showAvailableSeats(busNumber) == 0)
        return;
    
    printf("Enter Seat Number: ");
    scanf("%d", &seatNumber);
    
    if (isSeatAvailable(busNumber, seatNumber) == 0)
        return;
    
    printf("Enter Passenger Name: ");
    scanf("%s", passengerName);
    printf("Enter Passenger Age: ");
    scanf("%d", &age);
    
    updateSeatCount(busNumber, seatNumber);
    char *pnr = generatePNR();
    
    FILE *file = fopen("bookings.txt", "a");
    if (file == NULL) {
        printf("Error opening bookings file.\n");
        return;
    }
    fprintf(file, "%s %s %s %d %s %d\n", currentUser, pnr, passengerName, age, busNumber, seatNumber);
    fclose(file);

	system("cls");
    printf("\n=====================================\n");
    printf("        Booking Confirmation\n");
    printf("=====================================\n");
    printf("  PNR Number       : %s\n", pnr);
    printf("  Passenger Name   : %s\n", passengerName);
    printf("  Age              : %d\n", age);
    printf("  Bus Number       : %s\n", busNumber);
    printf("  Seat Number      : %d\n", seatNumber);
    printf("  From             : %s\n", source);
    printf("  To               : %s\n", destination);
    printf("-------------------------------------\n");
    printf("  Your booking is successful!\n");
    printf("  Please keep your PNR for reference.\n");
    printf("=====================================\n\n");
}


// Function to view the bookings done by the User
void viewBookings() {
    FILE *file = fopen("bookings.txt", "r");
    if (file == NULL) {
        printf("Error opening bookings file.\n");
        return;
    }
    
    char fileUsername[MAX_LENGTH], pnr[MAX_LENGTH];
    int found = 0;
    printf("\nYour Previous Bookings:\n");
    while (fscanf(file, "%s %s", fileUsername, pnr) != EOF) {
        if (strcmp(currentUser, fileUsername) == 0) {
            printf("PNR: %s\n", pnr);
            found = 1;
        }
    }
    fclose(file);
    
    if (!found) {
        printf("No bookings found for your account.\n");
    }
}



char *generatePNR() {
    static char pnr[MAX_LENGTH];
    sprintf(pnr, "PNR%04d", rand() % 10000);
    return pnr;
}


// Function to update the number of available seats in the Bus
void updateSeatCount(const char *busNumber, int seatNumber) {
    FILE *file = fopen("buses.txt", "r");
    if (file == NULL) {
        printf("Error opening buses file.\n");
        return;
    }

    FILE *tempFile = fopen("temp.txt", "w");
    if (tempFile == NULL) {
        printf("Error opening temporary file.\n");
        fclose(file);
        return;
    }

    char bNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH];
    int totalSeats, availableSeats;
    int found = 0;

    while (fscanf(file, "%s %s %s %d %d", bNumber, source, destination, &totalSeats, &availableSeats) != EOF) {
        if (strcmp(busNumber, bNumber) == 0) {
            found = 1;
            if (availableSeats > 0) {
                availableSeats--; // Reduce the available seats count
            } else {
                printf("No seats available on this bus.\n");
                fclose(file);
                fclose(tempFile);
                remove("temp.txt");
                return;
            }
        }
        fprintf(tempFile, "%s %s %s %d %d\n", bNumber, source, destination, totalSeats, availableSeats);
    }

    fclose(file);
    fclose(tempFile);

    if (found) {
        remove("buses.txt");
        rename("temp.txt", "buses.txt");
    } else {
        printf("Bus number %s not found.\n", busNumber);
        remove("temp.txt");
    }
}



// Function to show the list of buses between a certain route
int searchBuses(const char *source, const char *destination) {
    FILE *file = fopen("buses.txt", "r");
    if (file == NULL) {
        printf("Error opening buses file.\n");
        return 0;
    }

    char busNumber[MAX_LENGTH], busSource[MAX_LENGTH], busDestination[MAX_LENGTH];
    int totalSeats, availableSeats;
    int found = 0;

    printf("\nAvailable Buses from %s to %s:\n", source, destination);
    printf("------------------------------------------------------\n");
    printf("| Bus Number | Source | Destination | Available Seats |\n");
    printf("------------------------------------------------------\n");

    while (fscanf(file, "%s %s %s %d %d", busNumber, busSource, busDestination, &totalSeats, &availableSeats) != EOF) {
        if (strcmp(source, busSource) == 0 && strcmp(destination, busDestination) == 0 && availableSeats > 0) {
            printf("| %-10s | %-6s | %-11s | %-15d |\n", busNumber, busSource, busDestination, availableSeats);
            found = 1;
        }
    }

    printf("------------------------------------------------------\n");

    if (!found) {
    	system("cls");
        printf("No available buses found on this route. \nPlease try a different route \n\n");
        return 0;
    }

    fclose(file);
    return 1;
}


// Function to show the available seats in a bus
int showAvailableSeats(const char *busNumber) {
    FILE *file = fopen("buses.txt", "r");
    if (file == NULL) {
        printf("Error opening buses file.\n");
        return 0;
    }

    char bNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH];
    int totalSeats, availableSeats;
    int found = 0;

    while (fscanf(file, "%s %s %s %d %d", bNumber, source, destination, &totalSeats, &availableSeats) != EOF) {
        if (strcmp(busNumber, bNumber) == 0) {
            found = 1;
            break;
        }
    }
    fclose(file);

    if (!found) {
    	system("cls");
        printf("Bus number %s not found. \nPlease enter a correct number \n\n", busNumber);
        return 0;
    }

    int bookedSeats[totalSeats];
    memset(bookedSeats, 0, sizeof(bookedSeats));

    file = fopen("bookings.txt", "r");
    if (file != NULL) {
        char username[MAX_LENGTH], pnr[MAX_LENGTH], passengerName[MAX_LENGTH], bookedBus[MAX_LENGTH];
        int seatNumber, age;

        while (fscanf(file, "%s %s %s %d %s %d", username, pnr, passengerName, &age, bookedBus, &seatNumber) != EOF) {
            if (strcmp(busNumber, bookedBus) == 0) {
                bookedSeats[seatNumber - 1] = 1;
            }
        }
        fclose(file);
    }

    printf("\nAvailable Seats for Bus %s:\n", busNumber);
    printf("---------------------------------\n");

	int i;
    for (i = 0; i < totalSeats; i++) {
        if (bookedSeats[i] == 0) {
            printf("%d ", i + 1);
        }
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }

    printf("\n---------------------------------\n");
    return 1;
}


// Function to check if the seat number entered by the user is available or not
int isSeatAvailable(const char *busNumber, int seatNumber) {
    FILE *file = fopen("buses.txt", "r");
    if (file == NULL) {
        printf("Error opening buses file.\n");
        return 0;
    }

    char bNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH];
    int totalSeats, availableSeats;
    int found = 0;

    while (fscanf(file, "%s %s %s %d %d", bNumber, source, destination, &totalSeats, &availableSeats) != EOF) {
        if (strcmp(busNumber, bNumber) == 0) {
            found = 1;
            break;
        }
    }
    fclose(file);

    if (!found) {
        printf("Bus number %s not found.\n", busNumber);
        return 0;
    }

    if (seatNumber < 1 || seatNumber > totalSeats) {
        printf("Invalid seat number. Please enter a valid seat number.\n");
        return 0;
    }

    file = fopen("bookings.txt", "r");
    if (file != NULL) {
        char username[MAX_LENGTH], pnr[MAX_LENGTH], passengerName[MAX_LENGTH], bookedBus[MAX_LENGTH];
        int bookedSeat, age;

        while (fscanf(file, "%s %s %s %d %s %d", username, pnr, passengerName, &age, bookedBus, &bookedSeat) != EOF) {
            if (strcmp(busNumber, bookedBus) == 0 && seatNumber == bookedSeat) {
                fclose(file);
                system("cls");
                printf("The seat has already been booked. \nPlease try again with a different seat. \n\n");
                return 0;
            }
        }
        fclose(file);
    }

    return 1;
}



