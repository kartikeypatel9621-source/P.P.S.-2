#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50

// Structure for event details
struct Event {
    char name[MAX_NAME];
    char date[20];
    char venue[MAX_NAME];
    int capacity;
};

// Structure for attendee details
struct Attendee {
    int bookingId;
    char name[MAX_NAME];
    int ticketType;
    int price;
    int status;
    // 1 = Booked, 2 = Waitlisted, 0 = Cancelled
};

// Linked list node for waitlist
struct Node {
    int bookingId;
    struct Node *next;
};

struct Attendee *attendees = NULL;
int totalAttendees = 0;
int nextBookingId = 1001;

struct Node *front = NULL;
struct Node *rear = NULL;

// Find attendee by booking ID
int findAttendee(int id) {
    for (int i = 0; i < totalAttendees; i++) {
        if (attendees[i].bookingId == id)
            return i;
    }
    return -1;
}

// Add attendee to waitlist queue
int enqueue(int id) {
    struct Node *newNode = malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return 0;
    }

    newNode->bookingId = id;
    newNode->next = NULL;

    if (rear == NULL) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }

    return 1;
}

// Remove first attendee from waitlist
int dequeue() {
    if (front == NULL)
        return -1;

    struct Node *temp = front;
    int id = temp->bookingId;

    front = front->next;

    if (front == NULL)
        rear = NULL;

    free(temp);
    return id;
}

// Remove a particular attendee from waitlist
void removeFromWaitlist(int id) {
    struct Node *current = front;
    struct Node *previous = NULL;

    while (current != NULL) {
        if (current->bookingId == id) {
            if (previous == NULL)
                front = current->next;
            else
                previous->next = current->next;

            if (current == rear)
                rear = previous;

            free(current);
            return;
        }

        previous = current;
        current = current->next;
    }
}

// Count currently booked seats
int bookedSeats() {
    int count = 0;

    for (int i = 0; i < totalAttendees; i++) {
        if (attendees[i].status == 1)
            count++;
    }

    return count;
}

// Add a new event
void addEvent(struct Event *event, int *eventAdded) {
    if (*eventAdded) {
        printf("Event already exists!\n");
        return;
    }

    printf("Enter event name: ");
    scanf(" %49[^\n]", event->name);

    printf("Enter event date: ");
    scanf(" %19[^\n]", event->date);

    printf("Enter venue: ");
    scanf(" %49[^\n]", event->venue);

    printf("Enter seat capacity: ");
    if (scanf("%d", &event->capacity) != 1 ||
        event->capacity <= 0) {
        printf("Invalid capacity!\n");
        return;
    }

    *eventAdded = 1;
    printf("Event added successfully!\n");
}

// Load sample event and attendee data
void loadDemoData(struct Event *event, int *eventAdded) {
    if (*eventAdded || totalAttendees > 0) {
        printf("Load demo data before adding an event "
               "or attendees.\n");
        return;
    }

    strcpy(event->name, "Tech Fest 2026");
    strcpy(event->date, "30-10-2026");
    strcpy(event->venue, "Seminar Hall");
    event->capacity = 2;

    struct Attendee demo[] = {
        {1001, "Rahul Sharma", 1, 200, 1},
        {1002, "Aman Verma",   2, 500, 1},
        {1003, "Priya Singh",  1, 200, 2}
    };

    struct Attendee *temp = realloc(
        attendees, 3 * sizeof(struct Attendee)
    );

    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    attendees = temp;

    for (int i = 0; i < 3; i++)
        attendees[i] = demo[i];

    if (!enqueue(1003)) {
        free(attendees);
        attendees = NULL;
        totalAttendees = 0;
        printf("Could not load demo data.\n");
        return;
    }

    totalAttendees = 3;
    nextBookingId = 1004;
    *eventAdded = 1;

    printf("Demo data loaded successfully!\n");
    printf("2 tickets booked, 1 attendee waitlisted.\n");
}

// Book a ticket
void bookTicket(struct Event event) {
    char name[MAX_NAME];
    int type, price;

    printf("Enter attendee name: ");
    scanf(" %49[^\n]", name);

    printf("1. General Ticket - Rs. 200\n");
    printf("2. VIP Ticket     - Rs. 500\n");
    printf("Choose ticket type: ");

    if (scanf("%d", &type) != 1) {
        printf("Invalid input!\n");
        return;
    }

    if (type == 1)
        price = 200;
    else if (type == 2)
        price = 500;
    else {
        printf("Invalid ticket type!\n");
        return;
    }

    struct Attendee *temp = realloc(
        attendees,
        (totalAttendees + 1) * sizeof(struct Attendee)
    );

    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    attendees = temp;

    int index = totalAttendees;
    attendees[index].bookingId = nextBookingId++;
    strcpy(attendees[index].name, name);
    attendees[index].ticketType = type;
    attendees[index].price = price;

    if (bookedSeats() < event.capacity) {
        attendees[index].status = 1;
        printf("Ticket booked successfully!\n");
    } else {
        attendees[index].status = 2;

        if (!enqueue(attendees[index].bookingId)) {
            totalAttendees = index;
            printf("Booking could not be completed.\n");
            return;
        }

        printf("Event is full. Added to waitlist.\n");
    }

    printf("Booking ID: %d\n",
           attendees[index].bookingId);

    totalAttendees++;
}

// Cancel a ticket and promote the next attendee
void cancelTicket() {
    int id;

    printf("Enter booking ID to cancel: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input!\n");
        return;
    }

    int index = findAttendee(id);

    if (index == -1 || attendees[index].status == 0) {
        printf("Invalid booking ID or already cancelled!\n");
        return;
    }

    if (attendees[index].status == 2) {
        removeFromWaitlist(id);
        attendees[index].status = 0;
        printf("Waitlist booking cancelled.\n");
        return;
    }

    attendees[index].status = 0;
    printf("Ticket cancelled successfully.\n");

    while (front != NULL) {
        int nextId = dequeue();
        int nextIndex = findAttendee(nextId);

        if (nextIndex != -1 &&
            attendees[nextIndex].status == 2) {
            attendees[nextIndex].status = 1;

            printf("Seat allocated to %s "
                   "(Booking ID: %d)\n",
                   attendees[nextIndex].name, nextId);
            break;
        }
    }
}

// Display attendee list
void displayAttendees() {
    if (totalAttendees == 0) {
        printf("No attendees registered yet.\n");
        return;
    }

    printf("\n--- ATTENDEE LIST ---\n");

    for (int i = 0; i < totalAttendees; i++) {
        printf("ID: %d | Name: %s | ",
               attendees[i].bookingId,
               attendees[i].name);

        if (attendees[i].status == 1)
            printf("BOOKED");
        else if (attendees[i].status == 2)
            printf("WAITLISTED");
        else
            printf("CANCELLED");

        printf(" | Ticket: %s\n",
               attendees[i].ticketType == 1
               ? "General" : "VIP");
    }
}

// Generate event report
void eventReport(struct Event event) {
    int revenue = 0;
    int waitlisted = 0;

    for (int i = 0; i < totalAttendees; i++) {
        if (attendees[i].status == 1)
            revenue += attendees[i].price;

        if (attendees[i].status == 2)
            waitlisted++;
    }

    printf("\n--- EVENT REPORT ---\n");
    printf("Event: %s\n", event.name);
    printf("Date: %s\n", event.date);
    printf("Venue: %s\n", event.venue);
    printf("Total Capacity: %d\n", event.capacity);
    printf("Booked Seats: %d\n", bookedSeats());
    printf("Available Seats: %d\n",
           event.capacity - bookedSeats());
    printf("Waitlisted Attendees: %d\n", waitlisted);
    printf("Total Revenue: Rs. %d\n", revenue);
}

int main() {
    struct Event event;
    int choice;
    int eventAdded = 0;

    do {
        printf("\n===== COLLEGE EVENT MANAGEMENT =====\n");
        printf("1. Add Event\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. Display Attendees\n");
        printf("5. Event Report\n");
        printf("6. Load Demo Data\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please restart the program.\n");
            break;
        }

        switch (choice) {
            case 1:
                addEvent(&event, &eventAdded);
                break;

            case 2:
                if (!eventAdded) {
                    printf("Please add an event first!\n");
                    break;
                }
                bookTicket(event);
                break;

            case 3:
                if (!eventAdded) {
                    printf("Please add an event first!\n");
                    break;
                }
                cancelTicket();
                break;

            case 4:
                displayAttendees();
                break;

            case 5:
                if (!eventAdded) {
                    printf("Please add an event first!\n");
                    break;
                }
                eventReport(event);
                break;

            case 6:
                loadDemoData(&event, &eventAdded);
                break;

            case 7:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    free(attendees);

    while (front != NULL)
        dequeue();

    return 0;
}