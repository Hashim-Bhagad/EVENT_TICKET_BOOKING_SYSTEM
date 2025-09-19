/*
 * File: circular_queue.c
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Implements a Circular Queue for Last-Minute Bookings
 */

#include <stdio.h>
#include "circular_queue.h"

static int circularQueue[CMAX];
static int frontC = -1, rearC = -1;

// Initialize Circular Queue
void initCircularQueue() {
    frontC = rearC = -1;
}

// Check if full
int isFullCircular() {
    return ((frontC == 0 && rearC == CMAX - 1) || (frontC == rearC + 1));
}

// Check if empty
int isEmptyCircular() {
    return (frontC == -1);
}

// Enqueue
void enqueueCircular(int ticketID) {
    if (isFullCircular()) {
        printf("\n[Last-Minute Queue] All reserved seats are booked!\n");
        return;
    }
    if (frontC == -1)
        frontC = rearC = 0;
    else
        rearC = (rearC + 1) % CMAX;

    circularQueue[rearC] = ticketID;
    printf("\n[Last-Minute Queue] Ticket %d booked successfully.\n", ticketID);
}

// Dequeue
int dequeueCircular() {
    if (isEmptyCircular()) {
        printf("\n[Last-Minute Queue] No last-minute bookings to cancel.\n");
        return -1;
    }
    int cancelled = circularQueue[frontC];
    if (frontC == rearC)
        frontC = rearC = -1;
    else
        frontC = (frontC + 1) % CMAX;

    printf("\n[Last-Minute Queue] Ticket %d cancelled.\n", cancelled);
    return cancelled;
}

// Display
void displayCircular() {
    if (isEmptyCircular()) {
        printf("\n[Last-Minute Queue] No current bookings.\n");
        return;
    }
    printf("\n[Last-Minute Queue] Current Bookings: ");
    int i = frontC;
    while (1) {
        printf("%d ", circularQueue[i]);
        if (i == rearC) break;
        i = (i + 1) % CMAX;
    }
    printf("\n");
}
