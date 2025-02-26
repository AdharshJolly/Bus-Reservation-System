#include <stdio.h>

void main() {
	int ch;
	printf("\n===== Bus Reservation System =====\n");
    printf("1. User Menu\n");
    printf("2. Admin Menu\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &ch);
    
    switch(ch) {
    	case 1:
    		printf("Hi");
    		break;
    	case 2:
    		printf("Hello");
    		break;
    	case 3:
    		printf("Bye");
    		exit(0);
    		
    	default:
    		printf("Invalid");
	}
}
