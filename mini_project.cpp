#include <iostream>
#include <stdlib.h>
#include <cstring>

using namespace std;

// Passenge node
struct Passenger {
    int seatNumber;
    char name[50];
    int age;
    char gender;
    Passenger* next;
};

// Function prototypes
void bookTicket(int*, Passenger**);
void cancelTicket(int*, Passenger**);
void viewTrainStatus(int*);
void viewPassengerList(Passenger*);
void freeAll(Passenger**);

const int TOTAL_SEATS = 30;

int main() {
    int* seats = (int*)malloc(TOTAL_SEATS * sizeof(int)); // dynamically allocate seat array
    if (seats == NULL) {
        cout << "Memory allocation failed!" << endl;
        return 1;
    }

    // Initialize seats to 0 (available)
    for (int i = 0; i < TOTAL_SEATS; i++) {
        seats[i] = 0;
    }

    Passenger* head = NULL;
    int choice;

    do {
        cout << "\n===== Railway Reservation System =====\n";
        cout << "1. Book Ticket\n";
        cout << "2. Cancel Ticket\n";
        cout << "3. View Train Status\n";
        cout << "4. View Passenger List\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                bookTicket(seats, &head);
                break;
            case 2:
                cancelTicket(seats, &head);
                break;
            case 3:
                viewTrainStatus(seats);
                break;
            case 4:
                viewPassengerList(head);
                break;
            case 5:
                freeAll(&head);
                free(seats);
                cout << "Exiting the program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}

// Book a ticket
void bookTicket(int* seats, Passenger** head) {
    int seatFound = -1;
    for (int i = 0; i < TOTAL_SEATS; i++) {
        if (seats[i] == 0) {
            seatFound = i;
            break;
        }
    }

    if (seatFound == -1) {
        cout << "Sorry, all seats are booked!\n";
        return;
    }

    Passenger* newPassenger = (Passenger*)malloc(sizeof(Passenger));
    if (newPassenger == NULL) {
        cout << "Memory allocation failed!\n";
        return;
    }

    cin.ignore(); // Clear input buffer
    cout << "Enter name: ";
    cin.getline(newPassenger->name, 50);
    cout << "Enter age: ";
    cin >> newPassenger->age;
    cout << "Enter gender (M/F): ";
    cin >> newPassenger->gender;

    newPassenger->seatNumber = seatFound + 1;
    newPassenger->next = NULL;

    // Mark seat as booked
    seats[seatFound] = 1;

    // Add to linked list
    if (*head == NULL) {
        *head = newPassenger;
    } else {
        Passenger* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newPassenger;
    }

    cout << "Ticket booked successfully! Seat Number: " << newPassenger->seatNumber << "\n";
}

// Cancel a ticket
void cancelTicket(int* seats, Passenger** head) {
    int seatNum;
    cout << "Enter seat number to cancel (1-" << TOTAL_SEATS << "): ";
    cin >> seatNum;

    if (seatNum < 1 || seatNum > TOTAL_SEATS || seats[seatNum - 1] == 0) {
        cout << "Invalid seat number or seat is already available.\n";
        return;
    }

    Passenger* temp = *head;
    Passenger* prev = NULL;

    while (temp != NULL && temp->seatNumber != seatNum) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Passenger not found.\n";
        return;
    }

    if (prev == NULL) {
        *head = temp->next;
    } else {
        prev->next = temp->next;
    }

    free(temp);
    seats[seatNum - 1] = 0;

    cout << "Ticket cancelled for seat number " << seatNum << ".\n";
}

// View seat availability
void viewTrainStatus(int* seats) {
    cout << "\nTrain Seat Status:\n";
    for (int i = 0; i < TOTAL_SEATS; i++) {
        cout << "Seat " << (i + 1) << ": " << (seats[i] == 0 ? "Available" : "Booked") << "\n";
    }
}

// View list of passengers
void viewPassengerList(Passenger* head) {
    if (head == NULL) {
        cout << "No passengers have booked tickets.\n";
        return;
    }

    Passenger* temp = head;
    cout << "\nPassenger List:\n";
    while (temp != NULL) {
        cout << "Seat Number: " << temp->seatNumber
             << ", Name: " << temp->name
             << ", Age: " << temp->age
             << ", Gender: " << temp->gender << "\n";
        temp = temp->next;
    }
}

// Free all allocated memory
void freeAll(Passenger** head) {
    Passenger* temp;
    while (*head != NULL) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}
