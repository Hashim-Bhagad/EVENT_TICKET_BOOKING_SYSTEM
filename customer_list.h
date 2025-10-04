#ifndef CUSTOMER_LIST_H
#define CUSTOMER_LIST_H

// Ticket Node structure
typedef struct TicketNode {
    int ticketID;
    char customerName[50];
    struct TicketNode* next;
} TicketNode;

// Function declarations
void addTicket(int ticketID, char* name);
void cancelTicket(int ticketID);
void displayTickets();

#endif
