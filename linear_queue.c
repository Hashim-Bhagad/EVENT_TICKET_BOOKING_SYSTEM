/*
 * File: linear_queue.c
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Implements a Linear Queue for Normal Ticket Bookings
 */

#include <stdio.h>
#include "linear_queue.h"

static int linearQueue[MAX];
static int front = -1, rear = -1;

// Initialize the Linear Queue
void initLinearQueue() {
    front = rear = -1;
}

// Check if queue is full
int isFullLinear() {
    return (rear == MAX - 1);
}

// Check if queue is empty
int isEmptyLinear() {
    return (front == -1 || front > rear);
}

// Enqueue operation
void enqueueLinear(int ticketID) {
    if (isFullLinear()) {
        printf("\n[Normal Queue] Booking full! No more tickets available.\n");
        return;
    }
    if (front == -1) front = 0;
    linearQueue[++rear] = ticketID;
    printf("\n[Normal Queue] Ticket %d booked successfully.\n", ticketID);
}

// Dequeue operation
int dequeueLinear() {
    if (isEmptyLinear()) {
        printf("\n[Normal Queue] No bookings to cancel.\n");
        return -1;
    }
    int cancelled = linearQueue[front++];
    printf("\n[Normal Queue] Ticket %d cancelled.\n", cancelled);
    return cancelled;
}

// Display queue
void displayLinear() {
    if (isEmptyLinear()) {
        printf("\n[Normal Queue] No current bookings.\n");
        return;
    }
    printf("\n[Normal Queue] Current Bookings: ");
    for (int i = front; i <= rear; i++) {
        printf("%d ", linearQueue[i]);
    }
    printf("\n");
}
