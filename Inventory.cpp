#include "Inventory.h"
#include <iostream>
#include <algorithm>

Inventory::Node::~Node() {
        delete data;
}
// Constructor
Inventory::Inventory() {
    // Vector is automatically initialized as empty
}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
}
//This method must now dynamically allocate a new `Node` using new,
//assign `bookPtr` to the node's `data`, and then traverse the list to
//insert the node while maintaining alphabetical order by book title.

// Add a book to the inventory (sorted by title alphabetically)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) {
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }

    Node* newNode = new Node(bookPtr);

    if (head == nullptr || bookPtr->getTitle() < head->data->getTitle()) {
        newNode->next = head;
        head = newNode;
    }
    else {
        Node* current = head;
        while (current->next != nullptr && current->next->data->getTitle() < bookPtr->getTitle()) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
}

// Display all books in the inventory
void Inventory::displayAll() const {
    if (head == nullptr) {
        std::cout << "No books in inventory.\n";
        return;
    }

    std::cout << "\n=== INVENTORY CONTENTS ===\n";
    std::cout << "Total books: " << this->getBookCount() << "\n\n";
    
    Node* current = head;
    int count = 1;
    while (current != nullptr) {
        std::cout << "Book #" << count << ":\n";
        current->data->displayInfo();
        current = current->next;
    }
    std::cout << "\n";
}

// Remove a book by title
void Inventory::removeBook(const std::string& title) {
    Node* current = head;
    Node* previous = nullptr;
    while (current != nullptr && current->data->getTitle() != title) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        std::cout << "Book '" << title << "' not found in inventory.\n";
        return;
    }
    std::cout << "Removing book: " << current->data->getTitle() << "\n";

    if (previous == nullptr) {
        head = current->next;
    } else {
        previous->next = current->next;
    }
    delete current->data;
    delete current;
}

// Get the number of books
size_t Inventory::getBookCount() const {
    if (head == nullptr) {
        return 0;
    }
    int count = 0;
    Node* current = head;
    while (current != nullptr) {
        ++count;
        current = current->next;
    }
    return count;
}

// Search for a book by title
Book* Inventory::findBook(const std::string& title) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data->getTitle() == title) {
            return current->data;
        }
        current = current->next;
    }
    if (current == nullptr) {
        return nullptr;
    }
}

// Check if inventory is empty
bool Inventory::isEmpty() const {
    if (head == nullptr) {
        return true;
    }
    return false;
}