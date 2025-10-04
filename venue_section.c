/*
 * File: venue_section.c
 * Author: Hashim, Manish, Kavya, Vimal
 * Description: Implementation of Venue Sections using BST
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "venue_section.h"

// Create a new section node
SectionNode* createSectionNode(int id, char* name, int totalSeats, float price) {
    SectionNode* newNode = (SectionNode*)malloc(sizeof(SectionNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    newNode->sectionID = id;
    strcpy(newNode->sectionName, name);
    newNode->totalSeats = totalSeats;
    newNode->availableSeats = totalSeats;
    newNode->pricePerSeat = price;
    newNode->left = NULL;
    newNode->right = NULL;
    
    return newNode;
}

// Insert a section into BST
SectionNode* insertSection(SectionNode* root, int id, char* name, int totalSeats, float price) {
    // If tree is empty, create new node
    if (root == NULL) {
        return createSectionNode(id, name, totalSeats, price);
    }
    
    // If section ID already exists
    if (id == root->sectionID) {
        printf("[Venue] Section ID %d already exists!\n", id);
        return root;
    }
    
    // Insert in left subtree if id is smaller
    if (id < root->sectionID) {
        root->left = insertSection(root->left, id, name, totalSeats, price);
    }
    // Insert in right subtree if id is larger
    else {
        root->right = insertSection(root->right, id, name, totalSeats, price);
    }
    
    return root;
}

// Search for a section by ID
SectionNode* searchSection(SectionNode* root, int id) {
    // Base case: empty tree or found
    if (root == NULL || root->sectionID == id) {
        return root;
    }
    
    // Search left subtree
    if (id < root->sectionID) {
        return searchSection(root->left, id);
    }
    
    // Search right subtree
    return searchSection(root->right, id);
}

// Display all sections (in-order traversal - sorted by ID)
void displayAllSections(SectionNode* root) {
    if (root != NULL) {
        // Visit left subtree
        displayAllSections(root->left);
        
        // Print current node
        printf("ID: %d | %-15s | Available: %2d/%2d | Price: $%.2f\n",
               root->sectionID,
               root->sectionName,
               root->availableSeats,
               root->totalSeats,
               root->pricePerSeat);
        
        // Visit right subtree
        displayAllSections(root->right);
    }
}

// Display details of a specific section
void displaySectionDetails(SectionNode* section) {
    if (section == NULL) {
        printf("Venue Section not found!\n");
        return;
    }
    
    printf("\n========== Section Details ==========\n");
    printf("Section ID       : %d\n", section->sectionID);
    printf("Section Name     : %s\n", section->sectionName);
    printf("Total Seats      : %d\n", section->totalSeats);
    printf("Available Seats  : %d\n", section->availableSeats);
    printf("Booked Seats     : %d\n", section->totalSeats - section->availableSeats);
    printf("Price per Seat   : $%.2f\n", section->pricePerSeat);
    printf("=====================================\n");
}

// Book a seat in a specific section
int bookSeatInSection(SectionNode* root, int id) {
    SectionNode* section = searchSection(root, id);
    
    if (section == NULL) {
        printf("Venue Section ID %d not found!\n", id);
        return 0;
    }
    
    if (section->availableSeats <= 0) {
        printf("Venue No seats available in section '%s'!\n", section->sectionName);
        return 0;
    }
    
    section->availableSeats--;
    printf("Venue Seat booked in '%s' section. Remaining seats: %d/%d\n",
           section->sectionName, section->availableSeats, section->totalSeats);
    return 1;
}

// Release a seat in a section (when ticket is cancelled)
int releaseSeatInSection(SectionNode* root, int id) {
    SectionNode* section = searchSection(root, id);
    
    if (section == NULL) {
        printf("Venue Section ID %d not found!\n", id);
        return 0;
    }
    
    if (section->availableSeats >= section->totalSeats) {
        printf("Venue All seats are already available in section '%s'!\n", section->sectionName);
        return 0;
    }
    
    section->availableSeats++;
    printf("Venue Seat released in '%s' section. Available seats: %d/%d\n",
           section->sectionName, section->availableSeats, section->totalSeats);
    return 1;
}

// Initialize venue with default sections
void initVenueSections(SectionNode** root) {
    printf("\n[Venue] Initializing venue sections...\n");
    
    // Insert sections (order doesn't matter for BST)
    *root = insertSection(*root, 102, "VIP", 20, 150.00);
    *root = insertSection(*root, 101, "Balcony", 50, 100.00);
    *root = insertSection(*root, 103, "General", 100, 50.00);
    
    printf("Venue Venue sections initialized successfully!\n");
    printf("Venue Available sections:\n");
    displayAllSections(*root);
    printf("\n");
}