#include "bus_reservation.h"

// Function to add a bus
void addBus() {
    FILE *busesFile;
    char busNumber[10], source[50], destination[50], departureTime[20], arrivalTime[20];
    int seatCapacity;

    busesFile = fopen("buses.txt", "a");
    if (busesFile == NULL) {
        printf("Error: Could not open buses.txt file.\n");
        return;
    }

    printf("\nEnter Bus Number: ");
    scanf("%s", busNumber);
    printf("Enter Source: ");
    scanf("%s", source);
    printf("Enter Destination: ");
    scanf("%s", destination);
    printf("Enter Seat Capacity: ");
    scanf("%d", &seatCapacity);

    fprintf(busesFile, "%s %s %s %d %d\n", busNumber, strlwr(source), strlwr(destination), seatCapacity, seatCapacity);

    printf("Bus added successfully!\n");

    fclose(busesFile);
}


// Function to remove a bus
void removeBus() {
    FILE *busesFile = fopen("buses.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    
    char busNumberToRemove[MAX_LENGTH], busNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH];
    int seatCapacity;
    int found = 0;

    if (busesFile == NULL || tempFile == NULL) {
        printf("Error: Could not open buses.txt or temp.txt file.\n");
        return;
    }

    printf("\nEnter Bus Number to remove: ");
    scanf("%s", busNumberToRemove);

    while (fscanf(busesFile, "%s %s %s %d\n", busNumber, source, destination, &seatCapacity) != EOF) {
        if (strcmp(busNumber, busNumberToRemove) == 0) {
            found = 1;  
            continue;
        }
        
        fprintf(tempFile, "%s %s %s %d %d\n", busNumber, source, destination, seatCapacity, seatCapacity);
    }

    if (found) {
        printf("Bus %s removed successfully!\n", busNumberToRemove);
    } else {
        printf("Error: Bus with number %s not found.\n", busNumberToRemove);
    }

    fclose(busesFile);
    fclose(tempFile);

    remove("buses.txt");
    rename("temp.txt", "buses.txt");
}


// Function to handle the managing of buses
void manageBuses() {
    int choice;

    printf("\n===== Manage Buses =====\n");
    printf("1. Add Bus\n");
    printf("2. Remove Bus\n");
    printf("Enter your choice (1-2): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            addBus();
            break;
        case 2:
            removeBus();
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }
}



// Function to update seat availability for a given bus
void updateSeatAvailability() {
    FILE *busesFile = fopen("buses.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    
    char busNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH];
    int seatCapacity, totalSeats, seatsBooked, busFound = 0;
    char busToUpdate[10];
    int seatNumberToUpdate;
    int action;

    
    printf("Enter Bus Number: ");
    scanf("%s", busToUpdate);
    printf("Enter Seat Number to Update: ");
    scanf("%d", &seatNumberToUpdate);
    printf("\nEnter action \n1. Booked \n2. Available");
    scanf("%d", &action);

    if (busesFile == NULL || tempFile == NULL) {
        printf("Error: Could not open buses.txt or temporary file..\n");
        return;
    }


    while (fscanf(busesFile, "%s %s %s %d %d", busNumber, source, destination, &totalSeats, &seatCapacity) != EOF) {
        if (strcmp(busNumber, busToUpdate) == 0) {
            // Bus found, update seat availability
            busFound = 1;
            printf("Updating bus %s\n", busNumber);
            
            switch(action) {
            	case 1:
            		seatsBooked = seatCapacity - 1;
            		break;
            	case 2:
            		seatsBooked = seatCapacity + 1;
            		break;
            	case default:
            		printf("\nInvalid action");
            		fclose(busesFile);
	                fclose(tempFile);
	                return;
			}
            
            fprintf(tempFile, "%s %s %s %d %d", busNumber, source, destination, totalSeats, seatsBooked);
        } else {
            fprintf(tempFile, "%s %s %s %d %d", busNumber, source, destination, totalSeats, seatCapacity);
        }
    }

    if (!busFound) {
        printf("Error: Bus with the number %s not found.\n", busToUpdate);
    } else {
    	system("cls");
        printf("Seat availability updated successfully.\n\n");
    }

    fclose(busesFile);
    fclose(tempFile);

    remove("buses.txt");
    rename("temp.txt", "buses.txt");
}
