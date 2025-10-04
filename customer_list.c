#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "customer_list.h"

TicketNode* head = NULL; // head of linked list

// Add a ticket to the customer list
void addTicket(int ticketID, char* name) {
    TicketNode* newNode = (TicketNode*)malloc(sizeof(TicketNode));
    newNode->ticketID = ticketID;
    strcpy(newNode->customerName, name);
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        TicketNode* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("Ticket booked for %s (ID: %d)\n", name, ticketID);
}

// Cancel ticket (remove node by ticketID)
void cancelTicket(int ticketID) {
    TicketNode* temp = head;
    TicketNode* prev = NULL;

    while (temp != NULL && temp->ticketID != ticketID) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Ticket ID %d not found.\n", ticketID);
        return;
    }

    if (prev == NULL) {
        head = temp->next; // removing head
    } else {
        prev->next = temp->next;
    }

    printf("Ticket ID %d cancelled for %s.\n", temp->ticketID, temp->customerName);
    free(temp);
}

// Display all tickets
void displayTickets() {
    if (head == NULL) {
        printf("No customer tickets.\n");
        return;
    }
    printf("\n--- Customer Ticket List ---\n");
    TicketNode* temp = head;
    while (temp != NULL) {
        printf("Ticket ID: %d\nCustomer: %s\n", temp->ticketID, temp->customerName);
        temp = temp->next;
    }
}
