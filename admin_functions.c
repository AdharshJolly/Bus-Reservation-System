#include "bus_reservation.h"


// Function to show all the registered users in the system
void viewRegisteredUsers() {
    char username[MAX_LENGTH], password[MAX_LENGTH], email[MAX_LENGTH];
    FILE *file = fopen("users.txt", "r");
    
    if (file == NULL) {
        printf("Error: Could not open users.txt file.\n");
        return;
    }

    printf("\n===== Registered Users =====\n\n");
    printf("| %-20s | %-30s |\n", "Username", "Email Address");
    printf("|----------------------|--------------------------------|\n");

    while (fscanf(file, "%s %s %s", username, password, email) != EOF) {
        printf("| %-20s | %-30s |\n", username, email);
    }
    
    printf("\n\n\n\n");
    fclose(file);
}


// Function to show all the bookings done in the system
void viewAllBookings() {
    char username[MAX_LENGTH], busNumber[MAX_LENGTH], seatNumber[MAX_LENGTH], pnrNumber[MAX_LENGTH], passengerName[MAX_LENGTH], age[MAX_LENGTH];
    FILE *file = fopen("bookings.txt", "r");
    
    if (file == NULL) {
        printf("Error: Could not open bookings.txt file.\n");
        return;
    }

    printf("\n===== Booking Details =====\n\n");
    printf("| %-20s | %-20s | %-10s | %-10s | %-20s |\n", "Username", "Passenger", "Bus Number", "Seat No.", "PNR No.");
    printf("|----------------------|----------------------|------------|------------|----------------------|\n");

    while (fscanf(file, "%s %s %s %s %s %s", username, pnrNumber, passengerName, age, busNumber, seatNumber) != EOF) {
        printf("| %-20s | %-20s | %-10s | %-10s | %-20s |\n", username, passengerName, busNumber, seatNumber, pnrNumber);
    }

    printf("\n\n\n\n");
    fclose(file);
}



// Function to view all buses in the system
void viewAllBuses() {
    FILE *busesFile = fopen("buses.txt", "r");
    char busNumber[MAX_LENGTH], source[MAX_LENGTH], destination[MAX_LENGTH], departureTime[MAX_LENGTH], arrivalTime[MAX_LENGTH];
    int seatCapacity, totalSeats;

    if (busesFile == NULL) {
        printf("Error: Could not open buses.txt file.\n");
        return;
    }

    printf("\n===== Buses Details =====\n\n");
    printf("| %-10s | %-20s | %-8s | %-20s | %-8s | %-15s | %-11s |\n", "Bus Number", "Source", "Dep Time", "Destination", "Arr Time", "Available Seats", "Total Seats");
    printf("|------------|----------------------|----------|----------------------|----------|-----------------|-------------|\n");


    while (fscanf(busesFile, "%s %s %s %s %s %d %d", busNumber, source, destination, departureTime, arrivalTime, &totalSeats, &seatCapacity) != EOF) {
        printf("| %-10s | %-20s | %-8s | %-20s | %-8s | %-15d | %-11d |\n", busNumber, source, departureTime, destination, arrivalTime, seatCapacity, totalSeats);
    }

	printf("\n\n\n\n");
    fclose(busesFile);
}

