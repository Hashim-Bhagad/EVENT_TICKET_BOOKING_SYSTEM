/*
 * File: circular_queue.h
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Header file for Circular Queue (Last-Minute Bookings)
 */

#ifndef CIRCULAR_QUEUE_H
#define CIRCULAR_QUEUE_H

#define CMAX 10   // reserved seats for last-minute bookings

// Function prototypes
void initCircularQueue();
int isFullCircular();
int isEmptyCircular();
void enqueueCircular(int ticketID);
int dequeueCircular();
void displayCircular();

#endif
