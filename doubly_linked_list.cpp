/*
Student: Ananyashree Kothari (923697616/akothari@sfsu.edu)
File: doubly_linked_list.cpp
Milestone 1: Doubly Linked List
Description: Implements core methods for managing a doubly linked list in the project.
Change Log:
   - 2025-09-10: Initial Implementation (isEmpty, insertAtHead, insertAtTail, remove, removeHeaderNode, removeTailNode, moveNodeToHead, moveNodeToTail, clear, printList, reversePrintList)
   - 2025-09-10: Tailored print method to align with the given output.
*/

#include "doubly_linked_list.h"
#include "dll_node.h"

#include <iostream>git

// --- Constructor / Destructor ---

/**
 * @brief Initializing an empty doubly linked list.
 */
DoublyLinkedList::DoublyLinkedList() : head(nullptr), tail(nullptr) {}

/**
 * @brief This helps to delete all nodes in the list.
 */
DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

// --- basic queries ---

/**
 * @brief This checks if the list is empty.
 * @return true if the list is actually empty that is no nodes, otherwise false.
 */
bool DoublyLinkedList::isEmpty() {
    return head == nullptr;
}

// --- Insertion ---

/**
 * @brief This adds a new node with the specified key at the head of the list.
 */
void DoublyLinkedList::insertAtHead(int key) {
    DllNode* newNode = new DllNode(key);
    newNode->prev = nullptr;
    newNode->next = head;

    if (head) {
        head->prev = newNode;
    } else {
        tail = newNode;
    }
    head = newNode;
}

/**
 * @brief This adds a new node with the specified key at the tail of the linked list.
 */
void DoublyLinkedList::insertAtTail(int key) {
    DllNode* newNode = new DllNode(key);
    newNode->next = nullptr;
    newNode->prev = tail;

    if (tail) {
        tail->next = newNode;
    } else {
        head = newNode;
    }
    tail = newNode;
}
// --- Deletion ---

/**
 * @brief It searches for the first node with the given key and after the operation is completed, deletes it.
 *        If the key is not found, the dll remains unchanged.
 */
void DoublyLinkedList::remove(int key) {
    DllNode* nodeToRemove = head;
    while (nodeToRemove && nodeToRemove->key != key) nodeToRemove = nodeToRemove->next;
    if (!nodeToRemove) return; //Node not found

    // Update the next pointer of the previous node
    if (nodeToRemove->prev) nodeToRemove->prev->next = nodeToRemove->next;
    else           head = nodeToRemove->next;

    if (nodeToRemove->next) nodeToRemove->next->prev = nodeToRemove->prev;
    else           tail = nodeToRemove->prev;

    delete nodeToRemove;
}

/**
 * @brief It helps to remove the node at the head of the list, if one exists.
 */
void DoublyLinkedList::removeHeaderNode() {
    if (!head) return; // The list is empty

    DllNode* oHead = head;
    head = head->next;

    if (head) head->prev = nullptr;
    else      tail = nullptr; // list became empty

    delete oHead;
}

/**
 * @brief This method helps to remove the node at the tail of the list, if one exists.
 */
void DoublyLinkedList::removeTailNode() {
    if (!tail) return; // dll is empty

    DllNode* oTail = tail;
    tail = tail->prev;

    if (tail) tail->next = nullptr;
    else      head = nullptr; // dll became empty

    delete oTail;
}

// --- Node Movement ---

/**
 * @brief This method moves the first node with a key to the head of the list.
 *        If the node is not found or already exists at the head, no change takes place.
 */
void DoublyLinkedList::moveNodeToHead(int key) {
    DllNode* nodeToMove = head;
    while (nodeToMove && nodeToMove->key != key) nodeToMove = nodeToMove->next;
    if (!nodeToMove || nodeToMove == head) return;

    // Detach the node from its current position
    if (nodeToMove->prev) nodeToMove->prev->next = nodeToMove->next;
    if (nodeToMove->next) nodeToMove->next->prev = nodeToMove->prev;
    if (nodeToMove == tail) tail = nodeToMove->prev;

    // Attach at node at the head
    nodeToMove->prev = nullptr;
    nodeToMove->next = head;
    if (head) head->prev = nodeToMove;
    head = nodeToMove;

    if (!tail) tail = nodeToMove; // Handle the case of a 1-node list.
}

/**
 * @brief This method moves the first node whose key equals `key` to the tail of the dll.
 *        If the node is not found or already exists at the tail, no changes occur.
 */
void DoublyLinkedList::moveNodeToTail(int key) {
    DllNode* nodeToMove = head;
    while (nodeToMove && nodeToMove->key != key) nodeToMove = nodeToMove->next;
    if (!nodeToMove || nodeToMove == tail) return;

    // Detach node from its current position
    if (nodeToMove->prev) nodeToMove->prev->next = nodeToMove->next;
    else           head = nodeToMove->next;
    if (nodeToMove->next) nodeToMove->next->prev = nodeToMove->prev;

    // Attach node at tail
    nodeToMove->next = nullptr;
    nodeToMove->prev = tail;
    if (tail) tail->next = nodeToMove;
    tail = nodeToMove;

    if (!head) head = nodeToMove;
}

// --- Clear ---

/**
 * @brief This method deletes all nodes in the dll; Also resets the pointers to nullptr.
 */
void DoublyLinkedList::clear() {
    DllNode* currentNode = head;
    while (currentNode) {
        DllNode* nextNode = currentNode->next;
        delete currentNode;
        currentNode = nextNode;
    }
    head = nullptr;
    tail = nullptr;
}

// --- Printing ---

/**
 * @brief This method helps to print list contents from head to tail.
 */
void DoublyLinkedList::printList() {
    std::cout << "\nHere are the List contents:\n";  // Adds spacing
    for (DllNode* currentNode = head; currentNode; currentNode = currentNode->next) {
        std::cout << "Node key: " << currentNode->key << '\n';
    }
    std::cout << "End of List\n\n";  // Adds spacing
}

/**
 * @brief This method helps to print list contents in reverse.
 */
void DoublyLinkedList::reversePrintList() {
    std::cout << "Here are the List contents reversed:\n";
    for (DllNode* currentNode = tail; currentNode; currentNode = currentNode->prev) {
        std::cout << "Node key: " << currentNode->key << '\n';
    }
    std::cout << "End of List\n"; // Ensures no extra line at the very end
}


