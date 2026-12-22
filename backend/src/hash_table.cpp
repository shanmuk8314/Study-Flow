#ifndef STUDYFLOW_HASH_TABLE_CPP
#define STUDYFLOW_HASH_TABLE_CPP

#include "interfaces.cpp"

HashTable::HashTable() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    buckets[i] = nullptr;
  }
}

HashTable::~HashTable() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    Entry *current = buckets[i];

    while (current != nullptr) {
      Entry *nextEntry = current->next;
      // Delete only the hash entry, not the DLL node
      delete current;
      current = nextEntry;
    }

    buckets[i] = nullptr;
  }
}

int HashTable::hashFunction(int id) {
  if (id <= 0) {
    return -1;
  }
  return id % TABLE_SIZE;
}

bool HashTable::insertTask(int id, Node *taskNode) {
  if (id <= 0) {
    cout << "[HashTable Error] Invalid task ID (" << id
         << "). ID must be positive.\n";
    return false;
  }

  if (taskNode == nullptr) {
    cout << "[HashTable Error] Cannot insert a null Node pointer.\n";
    return false;
  }

  if (searchTask(id) != nullptr) {
    cout << "[HashTable Error] Duplicate task ID (" << id << ") rejected.\n";
    return false;
  }

  int index = hashFunction(id);
  Entry *newEntry = new Entry(id, taskNode);
  newEntry->next = buckets[index];
  buckets[index] = newEntry;
  return true;
}

Node *HashTable::searchTask(int id) {
  int index = hashFunction(id);
  if (index < 0) {
    return nullptr;
  }

  Entry *current = buckets[index];
  while (current != nullptr) {
    if (current->id == id) {
      return current->taskNode;
    }
    current = current->next;
  }

  return nullptr;
}

bool HashTable::deleteTask(int id) {
  int index = hashFunction(id);
  if (index < 0) {
    return false;
  }

  Entry *current = buckets[index];
  Entry *previous = nullptr;

  while (current != nullptr && current->id != id) {
    previous = current;
    current = current->next;
  }

  if (current == nullptr) {
    return false;
  }

  if (previous == nullptr) {
    buckets[index] = current->next;
  } else {
    previous->next = current->next;
  }

  // Delete only the hash entry, not the DLL node
  delete current;
  return true;
}

void HashTable::displayBuckets() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    cout << "Bucket " << i << ": ";
    Entry *current = buckets[i];

    if (current == nullptr) {
      cout << "(empty)";
    } else {
      while (current != nullptr) {
        cout << "[" << current->id << "]";
        if (current->next != nullptr) {
          cout << " -> ";
        }
        current = current->next;
      }
    }
    cout << "\n";
  }
}

#endif // STUDYFLOW_HASH_TABLE_CPP
