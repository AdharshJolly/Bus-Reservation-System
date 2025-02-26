#include "bus_reservation.h"

// Function to add a bus
void addBus() {
    FILE *busesFile;
    char busNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH], departureTime[MAX_LENGTH], arrivalTime[MAX_LENGTH];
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
    printf("Enter Departure Time (HH:MM): ");
    scanf("%s", departureTime);
    printf("Enter Destination: ");
    scanf("%s", destination);
    printf("Enter Arrival Time (HH:MM): ");
    scanf("%s", arrivalTime);
    printf("Enter Seat Capacity: ");
    scanf("%d", &seatCapacity);

    fprintf(busesFile, "%s %s %s %s %s %d %d\n", busNumber, strlwr(source), strlwr(destination), departureTime, arrivalTime, seatCapacity, seatCapacity);

    printf("Bus added successfully!\n");

    fclose(busesFile);
}


// Function to remove a bus
void removeBus() {
    FILE *busesFile = fopen("buses.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    
    char busNumberToRemove[MAX_LENGTH], busNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH], departureTime[MAX_LENGTH], arrivalTime[MAX_LENGTH];
    int seatCapacity, totalSeats;
    int found = 0;

    if (busesFile == NULL || tempFile == NULL) {
        printf("Error: Could not open buses.txt or temp.txt file.\n");
        return;
    }

    printf("\nEnter Bus Number to remove: ");
    scanf("%s", busNumberToRemove);

    while (fscanf(busesFile, "%s %s %s %s %s %d %d\n", busNumber, source, destination, departureTime, arrivalTime, &totalSeats, &seatCapacity) != EOF) {
        if (strcmp(busNumber, busNumberToRemove) == 0) {
            found = 1;  
            continue;
        }
        
        fprintf(tempFile, "%s %s %s %s %s %d %d\n", busNumber, source, destination, departureTime, arrivalTime, totalSeats, seatCapacity);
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
    printf("3. Return to Previous Menu\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &choice);
    
    if (scanf("%d", &choice) != 1) {
	    system("cls");
	    printf("\nInvalid input! Please enter a number.\n");
	    while (getchar() != '\n');
	    manageBuses();
	    return;
	}

    switch (choice) {
        case 1:
            addBus();
            break;
        case 2:
            removeBus();
            break;
        case 3:
        	return;
        default:
        	system("cls");
            printf("Invalid choice. Please try again.\n");
            manageBuses();
    }
}



// Function to update seat availability for a given bus
void updateSeatAvailability() {
    FILE *busesFile = fopen("buses.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    
    char busNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH], departureTime[MAX_LENGTH], arrivalTime[MAX_LENGTH];
    int seatCapacity, totalSeats, seatsBooked, busFound = 0;
    char busToUpdate[MAX_LENGTH];
    int action;

    
    printf("Enter Bus Number: ");
    scanf("%s", busToUpdate);
    printf("\n\n1. Add Seat \n2. Remove Seat \nEnter action: ");
    scanf("%d", &action);

    if (busesFile == NULL || tempFile == NULL) {
        printf("Error: Could not open buses.txt or temporary file..\n");
        return;
    }


    while (fscanf(tempFile, "%s %s %s %s %s %d %d\n", busNumber, source, destination, departureTime, arrivalTime, &totalSeats, &seatCapacity) != EOF) {
        if (strcmp(busNumber, busToUpdate) == 0) {
            // Bus found, update seat availability
            busFound = 1;
            printf("Updating bus %s\n", busNumber);
            
            switch(action) {
            	case 1:
            		seatsBooked = seatCapacity - 1;
            		if (seatsBooked < 0)
            			seatsBooked = 0;
            		break;
            	case 2:
            		seatsBooked = seatCapacity + 1;
            		if (seatsBooked > totalSeats) 
						seatsBooked = totalSeats;
            		break;
            	default:
            		printf("\nInvalid action");
            		fclose(busesFile);
	                fclose(tempFile);
	                return;
			}
            
            fprintf(tempFile, "%s %s %s %s %s %d %d\n", busNumber, source, destination, departureTime, arrivalTime, totalSeats, seatsBooked);
        } else {
            fprintf(tempFile, "%s %s %s %s %s %d %d\n", busNumber, source, destination, departureTime, arrivalTime, totalSeats, seatCapacity);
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
