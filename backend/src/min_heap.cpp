#ifndef STUDYFLOW_MIN_HEAP_CPP
#define STUDYFLOW_MIN_HEAP_CPP

#include "interfaces.cpp"
#include "task.cpp"

MinHeap::MinHeap() { size = 0; }

void MinHeap::clear() { size = 0; }

bool MinHeap::isEmpty() {
  if (size == 0) {
    return true;
  }
  return false;
}

int MinHeap::getSize() { return size; }

int MinHeap::getPriorityValue(string priority) {
  if (priority == "High") {
    return 1;
  }
  if (priority == "Medium") {
    return 2;
  }
  if (priority == "Low") {
    return 3;
  }
  return 4;
}

// Return true if first should be scheduled before second
bool MinHeap::comesBefore(Task first, Task second) {
  int firstPriority = getPriorityValue(first.priority);
  int secondPriority = getPriorityValue(second.priority);

  if (firstPriority != secondPriority) {
    if (firstPriority < secondPriority) {
      return true;
    } else {
      return false;
    }
  }

  if (first.deadline != second.deadline) {
    if (first.deadline < second.deadline) {
      return true;
    } else {
      return false;
    }
  }

  if (first.id < second.id) {
    return true;
  }
  return false;
}

// Move newly inserted task up until heap property holds
void MinHeap::heapifyUp(int index) {
  while (index > 0) {
    int parentIndex = (index - 1) / 2;

    if (comesBefore(heap[index], heap[parentIndex]) == true) {
      Task temp = heap[index];
      heap[index] = heap[parentIndex];
      heap[parentIndex] = temp;
      index = parentIndex;
    } else {
      break;
    }
  }
}

// Move root task down until heap property holds
void MinHeap::heapifyDown(int index) {
  while (true) {
    int bestIndex = index;
    int leftChild = 2 * index + 1;
    int rightChild = 2 * index + 2;

    if (leftChild < size) {
      if (comesBefore(heap[leftChild], heap[bestIndex]) == true) {
        bestIndex = leftChild;
      }
    }

    if (rightChild < size) {
      if (comesBefore(heap[rightChild], heap[bestIndex]) == true) {
        bestIndex = rightChild;
      }
    }

    if (bestIndex == index) {
      break;
    }

    Task temp = heap[index];
    heap[index] = heap[bestIndex];
    heap[bestIndex] = temp;
    index = bestIndex;
  }
}

bool MinHeap::insertTask(Task task) {
  string errorMessage = "";
  bool valid = isValidTask(task, errorMessage);
  if (valid == false) {
    return false;
  }

  if (task.status != "Pending") {
    return false;
  }

  if (size >= HEAP_SIZE) {
    return false;
  }

  heap[size] = task;
  heapifyUp(size);
  size = size + 1;
  return true;
}

bool MinHeap::getTop(Task &task) {
  if (size == 0) {
    return false;
  }

  task = heap[0];
  return true;
}

bool MinHeap::extractMin(Task &task) {
  if (size == 0) {
    return false;
  }

  task = heap[0];
  heap[0] = heap[size - 1];
  size = size - 1;

  if (size > 0) {
    heapifyDown(0);
  }

  return true;
}

// Rebuild heap from Doubly Linked List (Pending tasks only)
void MinHeap::buildHeap(Node *head) {
  clear();

  Node *current = head;
  while (current != nullptr) {
    if (current->task.status == "Pending") {
      insertTask(current->task);
    }
    current = current->next;
  }
}

// Print scheduled tasks without modifying the original heap
void MinHeap::displaySchedule() {
  if (size == 0) {
    cout << "No pending tasks to schedule.\n";
    return;
  }

  MinHeap tempHeap;
  tempHeap.size = size;
  for (int i = 0; i < size; i++) {
    tempHeap.heap[i] = heap[i];
  }

  cout << "--- Priority Schedule (Most Urgent First) ---\n";
  Task nextTask;
  while (tempHeap.isEmpty() == false) {
    bool extracted = tempHeap.extractMin(nextTask);
    if (extracted == true) {
      printTask(nextTask);
    }
  }
}

// Copy pending tasks in sorted order without modifying this heap
int MinHeap::copySorted(Task outTasks[], int maxTasks) {
  if (size == 0 || maxTasks <= 0) {
    return 0;
  }

  MinHeap tempHeap;
  tempHeap.size = size;
  for (int i = 0; i < size; i++) {
    tempHeap.heap[i] = heap[i];
  }

  int written = 0;
  Task nextTask;
  while (tempHeap.isEmpty() == false && written < maxTasks) {
    bool extracted = tempHeap.extractMin(nextTask);
    if (extracted == true) {
      outTasks[written] = nextTask;
      written = written + 1;
    }
  }

  return written;
}

#endif // STUDYFLOW_MIN_HEAP_CPP
