/*
 * File: main.c
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Event Ticket Booking System
 * Review-3: Adds Venue Sections using BST
 */

#include <stdio.h>
#include "linear_queue.h"
#include "circular_queue.h"
#include "customer_list.h"
#include "venue_section.h"

int ticketCounter = 1000;  // generate ticket IDs
SectionNode* venueRoot = NULL;  // BST root for venue sections

// Generate next ticket ID
int getNextTicketID() {
    return ticketCounter++;
}

int main() {
    int choice, ticketID, sectionID;
    char name[50];

    // Initialize all systems
    initLinearQueue();
    initCircularQueue();
    initVenueSections(&venueRoot);

    do {
        printf("\n========== Event Ticket Booking System ==========\n");
        printf("--- Queue Operations ---\n");
        printf("1. Book Ticket (Normal Queue)\n");
        printf("2. Cancel Ticket (Normal Queue)\n");
        printf("3. Book Last-Minute Ticket (Circular Queue)\n");
        printf("4. Cancel Last-Minute Ticket (Circular Queue)\n");
        printf("5. Display All Queue Bookings\n");
        
        printf("\n--- Customer List Operations ---\n");
        printf("6. Display Customer Ticket List\n");
        printf("7. Cancel Customer Ticket\n");
        
        printf("\n--- Venue Section Operations (BST) ---\n");
        printf("8. View All Venue Sections\n");
        printf("9. Search Specific Section\n");
        printf("10. Book Ticket in Specific Section\n");
        printf("11. Add New Venue Section\n");
        
        printf("\n0. Exit\n");
        printf("=================================================\n");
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

            case 8: // View All Venue Sections (BST Traversal)
                printf("\n========== All Venue Sections ==========\n");
                if (venueRoot == NULL) {
                    printf("No venue sections available.\n");
                } else {
                    displayAllSections(venueRoot);
                }
                printf("========================================\n");
                break;

            case 9: // Search Specific Section (BST Search)
                printf("\nAvailable Section IDs: 101-Balcony, 102-VIP, 103-General\n");
                printf("Enter Section ID to search: ");
                scanf("%d", &sectionID);
                {
                    SectionNode* section = searchSection(venueRoot, sectionID);
                    if (section != NULL) {
                        displaySectionDetails(section);
                    } else {
                        printf("[Venue] Section ID %d not found!\n", sectionID);
                    }
                }
                break;

            case 10: // Book Ticket in Specific Section (BST + Queue)
                printf("\n========== Available Sections ==========\n");
                displayAllSections(venueRoot);
                printf("========================================\n");
                printf("Enter Section ID (e.g., 101, 102, 103): ");
                scanf("%d", &sectionID);
                
                // First, try to book seat in the section
                if (bookSeatInSection(venueRoot, sectionID)) {
                    // If successful, proceed with ticket booking
                    ticketID = getNextTicketID();
                    printf("Enter customer name: ");
                    scanf("%s", name);
                    
                    // Add to normal queue
                    enqueueLinear(ticketID);
                    
                    // Add to customer list
                    addTicket(ticketID, name);
                    
                    printf("\n✓ Ticket booked successfully!\n");
                    printf("  Ticket ID: %d\n", ticketID);
                    printf("  Customer: %s\n", name);
                    printf("  Section: %d\n", sectionID);
                } else {
                    printf("\n✗ Booking failed! Please try another section.\n");
                }
                break;

            case 11: // Add New Venue Section (BST Insert)
                printf("Enter new Section ID: ");
                scanf("%d", &sectionID);
                
                // Check if section already exists
                if (searchSection(venueRoot, sectionID) != NULL) {
                    printf("[Venue] Section ID %d already exists!\n", sectionID);
                } else {
                    char sectionName[30];
                    int totalSeats;
                    float price;
                    
                    printf("Enter Section Name: ");
                    scanf("%s", sectionName);
                    printf("Enter Total Seats: ");
                    scanf("%d", &totalSeats);
                    printf("Enter Price per Seat: $");
                    scanf("%f", &price);
                    
                    venueRoot = insertSection(venueRoot, sectionID, sectionName, totalSeats, price);
                    printf("[Venue] Section '%s' (ID: %d) added successfully!\n", sectionName, sectionID);
                }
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