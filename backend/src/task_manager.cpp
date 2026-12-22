#ifndef STUDYFLOW_TASK_MANAGER_CPP
#define STUDYFLOW_TASK_MANAGER_CPP

#include "interfaces.cpp"
#include "task.cpp"
#include "doubly_linked_list.cpp"
#include "hash_table.cpp"
#include "min_heap.cpp"
#include "file_storage.cpp"

TaskManager::TaskManager() { storage = FileStorage("data/tasks.txt"); }

TaskManager::TaskManager(string storagePath) {
  storage = FileStorage(storagePath);
}

// Rebuild MinHeap from DoublyLinkedList (Pending tasks only)
void TaskManager::syncHeap() { taskHeap.buildHeap(taskList.getHead()); }

bool TaskManager::loadTasks() {
  bool loaded = storage.loadTasks(taskList, taskTable);
  syncHeap();
  return loaded;
}

bool TaskManager::saveTasks() { return storage.saveTasks(taskList); }

bool TaskManager::addTask(Task task) {
  string errorMessage = "";
  bool valid = isValidTask(task, errorMessage);
  if (valid == false) {
    cout << "[TaskManager Error] Invalid task: " << errorMessage << "\n";
    return false;
  }

  Node *existing = taskTable.searchTask(task.id);
  if (existing != nullptr) {
    cout << "[TaskManager Error] Duplicate task ID: " << task.id << "\n";
    return false;
  }

  Node *newNode = taskList.insertTask(task);
  if (newNode == nullptr) {
    return false;
  }

  bool insertedInTable = taskTable.insertTask(task.id, newNode);
  if (insertedInTable == false) {
    taskList.deleteNode(newNode);
    return false;
  }

  syncHeap();

  bool saved = saveTasks();
  if (saved == false) {
    cout << "[TaskManager Warning] Task added in memory, but file save failed.\n";
  }

  return true;
}

void TaskManager::viewAllTasks() { taskList.displayForward(); }

void TaskManager::viewAllTasksBackward() { taskList.displayBackward(); }

bool TaskManager::searchTask(int id, Task &foundTask) {
  Node *node = taskTable.searchTask(id);
  if (node == nullptr) {
    return false;
  }

  foundTask = node->task;
  return true;
}

bool TaskManager::updateTask(int id, Task updatedTask) {
  Node *node = taskTable.searchTask(id);
  if (node == nullptr) {
    cout << "[TaskManager Error] Task ID " << id << " not found.\n";
    return false;
  }

  bool updated = taskList.updateTask(node, updatedTask);
  if (updated == false) {
    return false;
  }

  syncHeap();

  bool saved = saveTasks();
  if (saved == false) {
    cout << "[TaskManager Warning] Task updated in memory, but file save failed.\n";
  }

  return true;
}

bool TaskManager::deleteTask(int id) {
  Node *node = taskTable.searchTask(id);
  if (node == nullptr) {
    return false;
  }

  bool removedFromTable = taskTable.deleteTask(id);
  if (removedFromTable == false) {
    return false;
  }

  bool removedFromList = taskList.deleteNode(node);
  if (removedFromList == false) {
    return false;
  }

  syncHeap();

  bool saved = saveTasks();
  if (saved == false) {
    cout << "[TaskManager Warning] Task deleted in memory, but file save failed.\n";
  }

  return true;
}

bool TaskManager::markCompleted(int id) {
  Node *node = taskTable.searchTask(id);
  if (node == nullptr) {
    cout << "[TaskManager Error] Task ID " << id << " not found.\n";
    return false;
  }

  if (node->task.status == "Completed") {
    return true;
  }

  Task updated = node->task;
  updated.status = "Completed";

  bool updatedInList = taskList.updateTask(node, updated);
  if (updatedInList == false) {
    return false;
  }

  syncHeap();

  bool saved = saveTasks();
  if (saved == false) {
    cout << "[TaskManager Warning] Task marked completed in memory, but file save failed.\n";
  }

  return true;
}

void TaskManager::displaySchedule() { taskHeap.displaySchedule(); }

bool TaskManager::getMostUrgentTask(Task &task) {
  return taskHeap.getTop(task);
}

int TaskManager::getTaskCount() { return taskList.getSize(); }

int TaskManager::getPendingCount() { return taskHeap.getSize(); }

int TaskManager::getCompletedCount() {
  int completed = taskList.getSize() - taskHeap.getSize();
  if (completed < 0) {
    return 0;
  }
  return completed;
}

// Copies all tasks from the Doubly Linked List without modifying it.
int TaskManager::getAllTasks(Task outTasks[], int maxTasks) {
  if (maxTasks <= 0) {
    return 0;
  }

  int written = 0;
  Node *current = taskList.getHead();

  while (current != nullptr && written < maxTasks) {
    outTasks[written] = current->task;
    written = written + 1;
    current = current->next;
  }

  return written;
}

// Copies pending tasks in Min-Heap scheduling order without modifying the heap.
int TaskManager::getScheduleTasks(Task outTasks[], int maxTasks) {
  return taskHeap.copySorted(outTasks, maxTasks);
}

#endif // STUDYFLOW_TASK_MANAGER_CPP
