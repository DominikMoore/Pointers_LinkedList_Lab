#include "Inventory.h"
#include <iostream>
#include <algorithm>

// Constructor
Inventory::Inventory() : head(nullptr){
    // Vector is automatically initialized as empty
}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
    for (Node* current = head; current != nullptr; ) {
        Node* nextNode = current->next;
        delete current->data;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

// Add a book to the inventory (sorted by title alphabetically)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) {
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }

    Node* newNode = new Node(bookPtr);

    // Find the correct position to insert (alphabetical order by title)
    if (head == nullptr || bookPtr->getTitle() < head->data->getTitle()) {
        newNode->next = head;
        head = newNode;
        std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
        return;
    }
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current->next == nullptr || bookPtr->getTitle() < current->next->data->getTitle()) {
            newNode->next = current->next;
            current->next = newNode;
            break;
        }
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
    size_t count = 0;

    for (Node* current = head; current != nullptr; current = current->next) {
        std::cout << "Book #" << ++count << ":\n";
        current->data->displayInfo();
    }

    std::cout << "Total books: " << count << "\n\n";
}

// Remove a book by title
void Inventory::removeBook(const std::string& title) {
    if (head == nullptr) {
        std::cout << "No books to remove.\n";
        return;
    }

    if (head->data->getTitle() == title) {
        Node* temp = head;
        head = head->next;
        delete temp->data;
        delete temp;
        std::cout << "Book '" << title << "' removed from inventory.\n";
        return;
    }
    for (Node* current = head; current->next != nullptr; current = current->next) {
        if (current->next->data->getTitle() == title) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp->data;
            delete temp;
            std::cout << "Book '" << title << "' removed from inventory.\n";
            return;
        }
    }

    std::cout << "Book '" << title << "' not found in inventory.\n";
}
// Get the number of books
size_t Inventory::getBookCount() const {
    size_t count = 0;
    for (Node* current = head; current != nullptr; current = current->next) {
        ++count;
    }
    return count;
}


// Search for a book by title
Book* Inventory::findBook(const std::string& title) const {
    for (Node* current = head; current != nullptr; current = current->next) {
        if (current->data->getTitle() == title) {
            return current->data;
        }
    }
    return nullptr;
}

// Check if inventory is empty
bool Inventory::isEmpty() const {
    return head == nullptr;
}