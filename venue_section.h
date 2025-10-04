/*
 * File: venue_section.h
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Header file for Venue Sections using BST
 */

#ifndef VENUE_SECTION_H
#define VENUE_SECTION_H

// BST Node for Venue Section
typedef struct SectionNode {
    int sectionID;              // Unique section ID (BST key)
    char sectionName[30];       // Section name (VIP, Balcony, etc.)
    int totalSeats;             // Total seats in section
    int availableSeats;         // Currently available seats
    float pricePerSeat;         // Price per seat
    int nextSeatNumber;         // Next seat number to assign (e.g., VIP-1, VIP-2)
    struct SectionNode* left;   // Left child
    struct SectionNode* right;  // Right child
} SectionNode;

// Function declarations
void initVenueSections(SectionNode** root);
SectionNode* insertSection(SectionNode* root, int id, char* name, int totalSeats, float price);
SectionNode* searchSection(SectionNode* root, int id);
void displayAllSections(SectionNode* root);
int bookSeatInSection(SectionNode* root, int id);
int releaseSeatInSection(SectionNode* root, int id);
void displaySectionDetails(SectionNode* section);

#endif