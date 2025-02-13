#ifndef BUS_RESERVATION_H
#define BUS_RESERVATION_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function prototypes
void initializeFiles();
void displayMenu();
void displayGreeting();


// User functions
void userMenu();
void userRegister();
void userLogin();
int isUsernameTaken(const char *username);
int searchBuses(const char *source, const char *destination);
void bookSeat();
int showAvailableSeats(const char *busNumber);
int isSeatAvailable(const char *busNumber, int seatNumber);
void viewBookings();
char *generatePNR();
void updateSeatCount(const char *busNumber, int seatNumber);


// Admin functions
void adminMenu();
void adminLogin();
void viewRegisteredUsers();
void viewAllBookings();
void viewAllBuses();
void manageBuses();
void addBus();
void removeBus();
void updateSeatAvailability();


extern char *greetings[];
extern char currentUser[MAX_LENGTH];

#endif
