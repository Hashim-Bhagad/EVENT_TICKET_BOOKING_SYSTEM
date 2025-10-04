/*
 * File: main.c
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Event Ticket Booking System
 * Review-2: Adds Linked List for Customer Ticket List
 */

#include <stdio.h>
#include "linear_queue.h"
#include "circular_queue.h"
#include "customer_list.h"

int ticketCounter = 1000;  // generate ticket IDs

// Generate next ticket ID
int getNextTicketID() {
    return ticketCounter++;
}

int main() {
    int choice, ticketID;
    char name[50];

    initLinearQueue();
    initCircularQueue();

    do {
        printf("\n========== Event Ticket Booking ==========\n");
        printf("1. Book Ticket (Normal)\n");
        printf("2. Cancel Ticket (Normal)\n");
        printf("3. Book Last-Minute Ticket\n");
        printf("4. Cancel Last-Minute Ticket\n");
        printf("5. Display All Queue Bookings\n");
        printf("6. Display Customer Ticket List\n");
        printf("7. Cancel Customer Ticket\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Normal Booking
                ticketID = getNextTicketID();
                printf("Enter customer name: ");
                scanf("%s", name);
                enqueueLinear(ticketID);
                addTicket(ticketID, name);
                printf("Normal Booking Successful! Ticket ID: %d\n", ticketID);
                break;

            case 2: // Cancel Normal Booking
                dequeueLinear();
                break;

            case 3: // Last-Minute Booking
                ticketID = getNextTicketID();
                printf("Enter customer name: ");
                scanf("%s", name);
                enqueueCircular(ticketID);
                addTicket(ticketID, name);
                printf("Last-Minute Booking Successful! Ticket ID: %d\n", ticketID);
                break;

            case 4: // Cancel Last-Minute
                dequeueCircular();
                break;

            case 5: // Display Queues
                printf("\n--- Normal Bookings ---\n");
                displayLinear();
                printf("\n--- Last-Minute Bookings ---\n");
                displayCircular();
                break;

            case 6: // Display Customer Ticket List
                displayTickets();
                break;

            case 7: // Cancel Customer Ticket
                printf("Enter Ticket ID to cancel: ");
                scanf("%d", &ticketID);
                cancelTicket(ticketID);
                break;

            case 0:
                printf("\nExiting system... Goodbye!\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
