#ifndef STUDYFLOW_DOUBLY_LINKED_LIST_CPP
#define STUDYFLOW_DOUBLY_LINKED_LIST_CPP

#include "interfaces.cpp"
#include "task.cpp"

DoublyLinkedList::DoublyLinkedList() {
  head = nullptr;
  tail = nullptr;
  count = 0;
}

DoublyLinkedList::~DoublyLinkedList() {
  Node *current = head;

  while (current != nullptr) {
    Node *nextNode = current->next;
    delete current;
    current = nextNode;
  }

  head = nullptr;
  tail = nullptr;
  count = 0;
}

Node *DoublyLinkedList::insertTask(Task task) {
  string errorMessage;
  if (!isValidTask(task, errorMessage)) {
    cout << "[DLL Error] Cannot insert invalid task: " << errorMessage << "\n";
    return nullptr;
  }

  Node *newNode = new Node(task);

  if (head == nullptr) {
    head = newNode;
    tail = newNode;
  } else {
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
  }

  count++;
  return newNode;
}

bool DoublyLinkedList::deleteNode(Node *target) {
  if (target == nullptr) {
    return false;
  }

  if (target == head) {
    head = target->next;
  }

  if (target == tail) {
    tail = target->prev;
  }

  if (target->prev != nullptr) {
    target->prev->next = target->next;
  }

  if (target->next != nullptr) {
    target->next->prev = target->prev;
  }

  delete target;
  count--;
  return true;
}

Node *DoublyLinkedList::searchById(int id) {
  if (id <= 0) {
    return nullptr;
  }

  Node *current = head;
  while (current != nullptr) {
    if (current->task.id == id) {
      return current;
    }
    current = current->next;
  }

  return nullptr;
}

bool DoublyLinkedList::updateTask(Node *target, Task updatedTask) {
  if (target == nullptr) {
    cout << "[DLL Error] Cannot update a null task node.\n";
    return false;
  }

  // Keep existing ID unchanged so HashTable stays in sync
  Task candidate = updatedTask;
  candidate.id = target->task.id;

  string errorMessage;
  if (!isValidTask(candidate, errorMessage)) {
    cout << "[DLL Error] Cannot update task: " << errorMessage << "\n";
    return false;
  }

  target->task = candidate;
  return true;
}

void DoublyLinkedList::displayForward() {
  if (head == nullptr) {
    cout << "No tasks available (list is empty).\n";
    return;
  }

  Node *current = head;
  while (current != nullptr) {
    printTask(current->task);
    current = current->next;
  }
}

void DoublyLinkedList::displayBackward() {
  if (tail == nullptr) {
    cout << "No tasks available (list is empty).\n";
    return;
  }

  Node *current = tail;
  while (current != nullptr) {
    printTask(current->task);
    current = current->prev;
  }
}

Node *DoublyLinkedList::getHead() { return head; }

Node *DoublyLinkedList::getTail() { return tail; }

bool DoublyLinkedList::isEmpty() {
  if (head == nullptr) {
    return true;
  }
  return false;
}

int DoublyLinkedList::getSize() { return count; }

#endif // STUDYFLOW_DOUBLY_LINKED_LIST_CPP
