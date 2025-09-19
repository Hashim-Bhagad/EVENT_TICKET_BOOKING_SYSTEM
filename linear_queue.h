/*
 * File: linear_queue.h
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Header file for Linear Queue (Normal Bookings)
 */

#ifndef LINEAR_QUEUE_H
#define LINEAR_QUEUE_H

#define MAX 50   // maximum seats for normal bookings

// Function prototypes
void initLinearQueue();
int isFullLinear();
int isEmptyLinear();
void enqueueLinear(int ticketID);
int dequeueLinear();
void displayLinear();

#endif
