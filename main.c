/*
 * File: main.c
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Event Ticket Booking System
 * Review-1: Implements Linear Queue (Normal Bookings) and Circular Queue (Last-Minute Bookings)
 */

#include <stdio.h>
#include "linear_queue.h"
#include "circular_queue.h"

int ticketCounter = 1000;  // generate ticket IDs

// Generate next ticket ID
int getNextTicketID() {
    return ticketCounter++;
}

int main() {
    int choice, ticketID;

    initLinearQueue();
    initCircularQueue();

    do {
        printf("\n========== Event Ticket Booking ==========\n");
        printf("1. Book Ticket (Normal)\n");
        printf("2. Cancel Ticket (Normal)\n");
        printf("3. Book Last-Minute Ticket\n");
        printf("4. Cancel Last-Minute Ticket\n");
        printf("5. Display All Bookings\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                ticketID = getNextTicketID();
                enqueueLinear(ticketID);
                break;

            case 2:
                dequeueLinear();
                break;

            case 3:
                ticketID = getNextTicketID();
                enqueueCircular(ticketID);
                break;

            case 4:
                dequeueCircular();
                break;

            case 5:
                displayLinear();
                displayCircular();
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
