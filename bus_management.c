#include <stdio.h>
#include <string.h>

#define MAX_SEATS 20

struct Passenger {
    int bookingId;
    char name[50];
    int seatNumber;
    int booked;
};

struct Passenger seats[MAX_SEATS];
int nextBookingId = 3001;

void initializeSeats() {
    for (int i = 0; i < MAX_SEATS; i++) {
        seats[i].seatNumber = i + 1;
        seats[i].booked = 0;
    }
}

void displaySeats() {
    printf("\n===== BUS SEAT STATUS =====\n");

    for (int i = 0; i < MAX_SEATS; i++) {
        printf("Seat %2d : %s\n",
               seats[i].seatNumber,
               seats[i].booked ? "Booked" : "Available");
    }
}

void bookSeat() {
    int seat;

    printf("\nEnter seat number (1-20): ");
    scanf("%d", &seat);

    if (seat < 1 || seat > MAX_SEATS) {
        printf("Invalid seat number!\n");
        return;
    }

    if (seats[seat - 1].booked) {
        printf("Seat is already booked!\n");
        return;
    }

    printf("Enter passenger name: ");
    scanf(" %49[^\n]", seats[seat - 1].name);

    seats[seat - 1].bookingId = nextBookingId++;
    seats[seat - 1].booked = 1;

    printf("\nBooking successful!\n");
    printf("Booking ID: %d\n",
           seats[seat - 1].bookingId);
}

void searchPassenger() {
    int id, found = 0;

    printf("\nEnter booking ID: ");
    scanf("%d", &id);

    for (int i = 0; i < MAX_SEATS; i++) {
        if (seats[i].booked &&
            seats[i].bookingId == id) {

            printf("\nPassenger Found!\n");
            printf("Name: %s\n", seats[i].name);
            printf("Seat: %d\n", seats[i].seatNumber);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Booking not found!\n");
    }
}

void cancelBooking() {
    int id, found = 0;

    printf("\nEnter booking ID: ");
    scanf("%d", &id);

    for (int i = 0; i < MAX_SEATS; i++) {
        if (seats[i].booked &&
            seats[i].bookingId == id) {

            seats[i].booked = 0;
            seats[i].name[0] = '\0';

            printf("Booking cancelled successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Booking not found!\n");
    }
}

void displayRoute() {
    printf("\n===== BUS ROUTE =====\n");
    printf("Mumbai -> Thane -> Pune -> Satara\n");
    printf("Departure: 08:00 AM\n");
    printf("Ticket Price: Rs.500\n");
}

int main() {
    int choice;

    initializeSeats();

    do {
        printf("\n===== BUS MANAGEMENT SYSTEM =====\n");
        printf("1. Display Route\n");
        printf("2. Display Seats\n");
        printf("3. Book Seat\n");
        printf("4. Search Passenger\n");
        printf("5. Cancel Booking\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRoute();
                break;

            case 2:
                displaySeats();
                break;

            case 3:
                bookSeat();
                break;

            case 4:
                searchPassenger();
                break;

            case 5:
                cancelBooking();
                break;

            case 6:
                printf("Bus system closed.\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}
