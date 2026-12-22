
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

#include <iostream>
#include <string>
using namespace std;

#include "doubly_linked_list.cpp"
#include "file_storage.cpp"
#include "hash_table.cpp"
#include "http_server.cpp"
#include "interfaces.cpp"
#include "min_heap.cpp"
#include "task.cpp"
#include "task_manager.cpp"
#include <cstdio>

// Test counters
int testsPassed = 0;
int testsFailed = 0;

// Function to check whether a test passed
void checkTest(bool passed, string testName) {

  if (passed == true) {
    cout << "[PASS] " << testName << "\n";
    testsPassed = testsPassed + 1;
  } else {
    cout << "[FAIL] " << testName << "\n";
    testsFailed = testsFailed + 1;
  }
}

// Function to add a task
bool addTaskHelper(DoublyLinkedList &list, HashTable &table, Task task) {

  string errorMessage;

  // Check task information
  bool valid = isValidTask(task, errorMessage);

  if (valid == false) {
    cout << "Rejected: " << errorMessage << "\n";
    return false;
  }

  // Check whether ID already exists
  Node *existingNode = table.searchTask(task.id);

  if (existingNode != nullptr) {
    cout << "Duplicate task ID: " << task.id << "\n";
    return false;
  }

  // Add task to linked list
  Node *newNode = list.insertTask(task);

  if (newNode == nullptr) {
    return false;
  }

  // Add task to hash table
  bool inserted = table.insertTask(task.id, newNode);

  if (inserted == false) {
    list.deleteNode(newNode);
    return false;
  }

  return true;
}

// Function to delete a task
bool deleteTaskHelper(DoublyLinkedList &list, HashTable &table, int id) {

  Node *node = table.searchTask(id);

  if (node == nullptr) {
    return false;
  }

  bool deletedFromTable = table.deleteTask(id);

  if (deletedFromTable == false) {
    return false;
  }

  bool deletedFromList = list.deleteNode(node);

  if (deletedFromList == false) {
    return false;
  }

  return true;
}

// Function to check whether a task has the expected name
bool taskHasName(HashTable &table, int id, string expectedName) {

  Node *node = table.searchTask(id);

  if (node == nullptr) {
    return false;
  }

  if (node->task.name == expectedName) {
    return true;
  }

  return false;
}

// Function to check whether a task is completed
bool taskIsCompleted(HashTable &table, int id) {

  Node *node = table.searchTask(id);

  if (node == nullptr) {
    return false;
  }

  if (node->task.status == "Completed") {
    return true;
  }

  return false;
}

// Main function
int main(int argc, char *argv[]) {

  if (argc > 1) {
    string arg = argv[1];
    if (arg == "--server") {
      TaskManager serverManager;
      serverManager.loadTasks();
      HttpServer server(&serverManager, 8080);
      server.start();
      return 0;
    }
  }

  cout << "==============================================\n";
  cout << " StudyFlow - Stage 2 Data Structure Tests\n";
  cout << "==============================================\n";

  DoublyLinkedList taskList;
  HashTable taskTable;

  // TEST 1: Empty list

  cout << "\n--- Empty List Test ---\n";

  checkTest(taskList.isEmpty(), "New list is empty");

  checkTest(taskList.getSize() == 0, "Empty list size is 0");

  checkTest(taskTable.searchTask(1) == nullptr, "Empty hash table search");

  bool emptyDelete = deleteTaskHelper(taskList, taskTable, 1);

  checkTest(emptyDelete == false, "Cannot delete from empty list");

  taskList.displayForward();
  taskList.displayBackward();

  // TEST 2: Insert tasks

  cout << "\n--- Insert Tasks Test ---\n";

  Task t1 = {1, "Graphs Assignment", "ADS", "2026-12-28", "High", "Pending"};

  Task t2 = {2,        "Normalization Notes", "DBMS", "2026-12-30", "Medium",
             "Pending"};

  Task t3 = {5, "Process Scheduling Lab", "OS", "2027-01-05", "Low", "Pending"};

  bool added1 = addTaskHelper(taskList, taskTable, t1);
  checkTest(added1, "Insert task ID 1");

  bool added2 = addTaskHelper(taskList, taskTable, t2);
  checkTest(added2, "Insert task ID 2");

  bool added3 = addTaskHelper(taskList, taskTable, t3);
  checkTest(added3, "Insert task ID 5");

  checkTest(taskList.getSize() == 3, "List size is 3 after insertion");

  // TEST 3: Hash collisions

  cout << "\n--- Hash Collision Test ---\n";

  Task t11 = {11, "Trees Revision", "ADS", "2027-01-02", "High", "Pending"};

  Task t21 = {21,       "SQL Joins Practice", "DBMS", "2027-01-04", "Medium",
              "Pending"};

  bool added11 = addTaskHelper(taskList, taskTable, t11);
  checkTest(added11, "Insert colliding task ID 11");

  bool added21 = addTaskHelper(taskList, taskTable, t21);
  checkTest(added21, "Insert colliding task ID 21");

  taskTable.displayBuckets();

  // TEST 4: Search existing tasks

  cout << "\n--- Search Existing Tasks ---\n";

  bool found1 = taskHasName(taskTable, 1, "Graphs Assignment");
  checkTest(found1, "Find task ID 1");

  bool found11 = taskHasName(taskTable, 11, "Trees Revision");
  checkTest(found11, "Find task ID 11");

  bool found21 = taskHasName(taskTable, 21, "SQL Joins Practice");
  checkTest(found21, "Find task ID 21");

  // TEST 5: Search invalid IDs

  cout << "\n--- Search Invalid IDs ---\n";

  checkTest(taskTable.searchTask(999) == nullptr, "Search nonexistent ID");

  checkTest(taskTable.searchTask(0) == nullptr, "Search zero ID");

  checkTest(taskTable.searchTask(-7) == nullptr, "Search negative ID");

  // TEST 6: Duplicate ID

  cout << "\n--- Duplicate ID Test ---\n";

  Task duplicate = {11,    "Duplicate Entry", "ADS", "2027-01-10",
                    "Low", "Pending"};

  bool duplicateAdded = addTaskHelper(taskList, taskTable, duplicate);

  checkTest(duplicateAdded == false, "Reject duplicate ID");

  Node *existingTask = taskTable.searchTask(11);

  bool duplicateInserted = taskTable.insertTask(11, existingTask);

  checkTest(duplicateInserted == false, "Hash table rejects duplicate ID");

  // TEST 7: Update task

  cout << "\n--- Update Task Test ---\n";

  Task updated = {
      2, "B-Trees & Indexing Notes", "DBMS", "2027-01-03", "High", "Completed"};

  Node *taskToUpdate = taskTable.searchTask(2);

  bool updateResult = taskList.updateTask(taskToUpdate, updated);

  checkTest(updateResult, "Update task ID 2");

  bool completed = taskIsCompleted(taskTable, 2);

  checkTest(completed, "Updated task status is Completed");

  // TEST 8: Forward traversal

  cout << "\n--- Forward Traversal ---\n";

  taskList.displayForward();

  // TEST 9: Backward traversal

  cout << "\n--- Backward Traversal ---\n";

  taskList.displayBackward();

  // TEST 10: Delete task

  cout << "\n--- Delete Task Test ---\n";

  bool deleted = deleteTaskHelper(taskList, taskTable, 11);

  checkTest(deleted, "Delete task ID 11");

  checkTest(taskTable.searchTask(11) == nullptr,
            "Deleted task is removed from hash table");

  checkTest(taskList.searchById(11) == nullptr,
            "Deleted task is removed from linked list");

  bool task1Exists = taskTable.searchTask(1) != nullptr;

  bool task21Exists = taskTable.searchTask(21) != nullptr;

  bool otherTasksExist = false;

  if (task1Exists == true) {
    if (task21Exists == true) {
      otherTasksExist = true;
    }
  }

  checkTest(otherTasksExist, "Other colliding tasks still exist");

  checkTest(taskList.getSize() == 4, "List size is now 4");

  taskTable.displayBuckets();

  // TEST 11: Invalid task information

  cout << "\n--- Invalid Task Tests ---\n";

  Task badId = {-5, "Bad ID", "ADS", "2026-12-30", "High", "Pending"};

  Task badName = {30, "   ", "ADS", "2026-12-30", "High", "Pending"};

  Task badSubject = {31, "Valid Name", "", "2026-12-30", "High", "Pending"};

  Task badDateFormat = {32,           "Valid Name", "OS",
                        "30-12-2026", "High",       "Pending"};

  Task badDateCalendar = {33,           "Valid Name", "OS",
                          "2026-02-29", "High",       "Pending"};

  Task badPriority = {34,           "Valid Name", "OS",
                      "2026-12-30", "Urgent",     "Pending"};

  Task badStatus = {35, "Valid Name", "OS", "2026-12-30", "Low", "InProgress"};

  Task validLeapDate = {36,           "Leap Day Test", "ADS",
                        "2028-02-29", "Low",           "Pending"};

  bool result1 = addTaskHelper(taskList, taskTable, badId);
  checkTest(result1 == false, "Reject negative ID");

  bool result2 = addTaskHelper(taskList, taskTable, badName);
  checkTest(result2 == false, "Reject blank task name");

  bool result3 = addTaskHelper(taskList, taskTable, badSubject);
  checkTest(result3 == false, "Reject empty subject");

  bool result4 = addTaskHelper(taskList, taskTable, badDateFormat);
  checkTest(result4 == false, "Reject incorrect date format");

  bool result5 = addTaskHelper(taskList, taskTable, badDateCalendar);
  checkTest(result5 == false, "Reject invalid calendar date");

  bool result6 = addTaskHelper(taskList, taskTable, badPriority);
  checkTest(result6 == false, "Reject invalid priority");

  bool result7 = addTaskHelper(taskList, taskTable, badStatus);
  checkTest(result7 == false, "Reject invalid status");

  bool result8 = addTaskHelper(taskList, taskTable, validLeapDate);
  checkTest(result8, "Accept valid leap-year date");

  // Stage 3: Min-Heap scheduling tests
  cout << "\n==============================================\n";
  cout << " StudyFlow - Stage 3 Min-Heap Tests\n";
  cout << "==============================================\n";

  MinHeap heap;
  Task outTask;

  // HEAP TEST 1: Empty heap
  cout << "\n--- Heap Test 1: Empty Heap ---\n";
  checkTest(heap.isEmpty() == true, "New heap is empty");
  checkTest(heap.getSize() == 0, "Empty heap size is 0");
  checkTest(heap.getTop(outTask) == false,
            "getTop returns false on empty heap");
  checkTest(heap.extractMin(outTask) == false,
            "extractMin returns false on empty heap");
  heap.displaySchedule();

  // HEAP TEST 2: Insert one task
  cout << "\n--- Heap Test 2: Insert One Task ---\n";
  Task hLow = {10, "Read Chapter 4", "OS", "2027-01-10", "Low", "Pending"};
  bool hInsertOne = heap.insertTask(hLow);
  checkTest(hInsertOne == true, "Insert single task into heap");
  checkTest(heap.getSize() == 1, "Heap size is 1");
  bool gotSingleTop = heap.getTop(outTask);
  checkTest(gotSingleTop == true, "getTop succeeds with 1 task");
  checkTest(outTask.id == 10, "Top task ID is 10");

  // HEAP TEST 3, 4, 5, 6, 7: Priority, deadline, and tie-breaking
  cout << "\n--- Heap Tests 3-7: Priority, Deadline & Tie-Breaking ---\n";
  Task hMedLate = {20, "ER Diagram", "DBMS", "2027-01-12", "Medium", "Pending"};
  Task hMedEarly = {21, "SQL Sheet", "DBMS", "2027-01-03", "Medium", "Pending"};
  Task hHighLate = {30, "Heap Quiz", "ADS", "2027-01-08", "High", "Pending"};
  Task hHighEarlyB = {32, "DP Sheet", "ADS", "2027-01-01", "High", "Pending"};
  Task hHighEarlyA = {31, "Graph Lab", "ADS", "2027-01-01", "High", "Pending"};
  Task hCompleted = {40, "Done Work", "OS", "2026-12-20", "High", "Completed"};

  checkTest(heap.insertTask(hMedLate) == true, "Insert Medium late task");
  checkTest(heap.insertTask(hMedEarly) == true, "Insert Medium early task");
  checkTest(heap.insertTask(hHighLate) == true, "Insert High late task");
  checkTest(heap.insertTask(hHighEarlyB) == true,
            "Insert High early task ID 32");
  checkTest(heap.insertTask(hHighEarlyA) == true,
            "Insert High early task ID 31");

  // HEAP TEST 8: Completed tasks excluded
  cout << "\n--- Heap Test 8: Exclude Completed Tasks ---\n";
  bool completedInserted = heap.insertTask(hCompleted);
  checkTest(completedInserted == false, "Completed task is rejected by heap");
  checkTest(heap.getSize() == 6, "Heap size remains 6");

  // Display schedule (must not modify heap)
  heap.displaySchedule();
  checkTest(heap.getSize() == 6,
            "displaySchedule does not modify original heap");

  // HEAP TEST 9 & 10: Extract root and verify complete sorted order
  // Expected order: 31, 32, 30, 21, 20, 10
  cout << "\n--- Heap Tests 9 & 10: Extraction Order ---\n";
  int expectedOrder[6] = {31, 32, 30, 21, 20, 10};
  bool orderCorrect = true;

  for (int i = 0; i < 6; i++) {
    bool extracted = heap.extractMin(outTask);
    if (extracted == false) {
      orderCorrect = false;
    } else {
      if (outTask.id != expectedOrder[i]) {
        orderCorrect = false;
      }
    }
  }

  checkTest(orderCorrect == true, "Extracted order is 31, 32, 30, 21, 20, 10");
  checkTest(heap.isEmpty() == true, "Heap is empty after extracting all tasks");

  // HEAP TEST 11: Capacity limit (HEAP_SIZE = 1000)
  cout << "\n--- Heap Test 11: Capacity Limit ---\n";
  heap.clear();
  bool allFit = true;
  for (int i = 1; i <= HEAP_SIZE; i++) {
    Task capTask = {i, "Cap Task", "ADS", "2027-01-15", "Low", "Pending"};
    bool ok = heap.insertTask(capTask);
    if (ok == false) {
      allFit = false;
    }
  }
  checkTest(allFit == true, "Inserted exactly HEAP_SIZE (1000) tasks");
  checkTest(heap.getSize() == HEAP_SIZE, "Heap size is 1000");

  Task overflowTask = {1001,         "Overflow", "ADS",
                       "2027-01-15", "High",     "Pending"};
  checkTest(heap.insertTask(overflowTask) == false,
            "1001st task is rejected safely");
  checkTest(heap.getSize() == HEAP_SIZE, "Heap size stays at 1000");

  // HEAP TEST 12: Rebuild heap from Doubly Linked List (exclude Completed)
  cout << "\n--- Heap Test 12: Build Heap from Doubly Linked List ---\n";
  // taskList currently holds:
  //   ID 1  (High,   2026-12-28, Pending)
  //   ID 2  (High,   2027-01-03, Completed) -> must be excluded
  //   ID 5  (Low,    2027-01-05, Pending)
  //   ID 21 (Medium, 2027-01-04, Pending)
  //   ID 36 (Low,    2028-02-29, Pending)
  heap.buildHeap(taskList.getHead());
  checkTest(heap.getSize() == 4,
            "buildHeap includes 4 Pending tasks and excludes Completed ID 2");

  int expectedListOrder[4] = {1, 21, 5, 36};
  bool listOrderCorrect = true;
  for (int i = 0; i < 4; i++) {
    bool extracted = heap.extractMin(outTask);
    if (extracted == false) {
      listOrderCorrect = false;
    } else {
      if (outTask.id != expectedListOrder[i]) {
        listOrderCorrect = false;
      }
    }
  }
  checkTest(listOrderCorrect == true,
            "Rebuilt heap extracts Pending tasks in order 1, 21, 5, 36");

  // Stage 4: File storage tests
  cout << "\n==============================================\n";
  cout << " StudyFlow - Stage 4 File Storage Tests\n";
  cout << "==============================================\n";

  string testFile = "data/test_tasks.txt";
  string corruptFile = "data/test_corrupt_tasks.txt";
  string missingFile = "data/does_not_exist.txt";

  FileStorage storage(testFile);

  // FILE TEST 1: Save empty list and reload
  cout << "\n--- File Test 1: Save & Load Empty List ---\n";
  DoublyLinkedList emptyList;
  HashTable emptyTable;
  checkTest(storage.saveTasks(emptyList) == true, "Save empty list succeeds");

  DoublyLinkedList reloadEmptyList;
  HashTable reloadEmptyTable;
  checkTest(storage.loadTasks(reloadEmptyList, reloadEmptyTable) == true,
            "Load empty file succeeds");
  checkTest(reloadEmptyList.isEmpty() == true,
            "Reloaded empty list has 0 tasks");

  // FILE TEST 2, 3, 4, 8, 9: Save multiple tasks (incl. Completed & special
  // chars)
  cout << "\n--- File Tests 2-4, 8-9: Save & Reload Multiple Tasks ---\n";
  DoublyLinkedList saveList;
  HashTable saveTable;
  Task f1 = {101,          "Trees, Graphs | Heaps",
             "ADS\\CS201", "2027-01-10",
             "High",       "Pending"};
  Task f2 = {102,        "Normalization Notes", "DBMS", "2027-01-15", "Medium",
             "Completed"};
  Task f3 = {103, "Deadlock Lab", "OS", "2027-01-12", "Low", "Pending"};

  addTaskHelper(saveList, saveTable, f1);
  addTaskHelper(saveList, saveTable, f2);
  addTaskHelper(saveList, saveTable, f3);
  checkTest(storage.saveTasks(saveList) == true, "Save 3 tasks succeeds");

  DoublyLinkedList loadedList;
  HashTable loadedTable;
  checkTest(storage.loadTasks(loadedList, loadedTable) == true,
            "Load saved tasks succeeds");
  checkTest(loadedList.getSize() == 3, "Loaded list size is 3");

  // Verify all 6 fields preserved for ID 101 (including comma, |, and \)
  Node *l101 = loadedTable.searchTask(101);
  bool fields101Match = false;
  if (l101 != nullptr) {
    if (l101->task.id == 101) {
      if (l101->task.name == "Trees, Graphs | Heaps") {
        if (l101->task.subject == "ADS\\CS201") {
          if (l101->task.deadline == "2027-01-10") {
            if (l101->task.priority == "High") {
              if (l101->task.status == "Pending") {
                fields101Match = true;
              }
            }
          }
        }
      }
    }
  }
  checkTest(fields101Match == true,
            "All 6 fields preserved for ID 101 (incl. | and \\)");

  // Verify Completed task ID 102 loaded in both DLL and HashTable
  Node *l102Table = loadedTable.searchTask(102);
  Node *l102List = loadedList.searchById(102);
  bool completedPreserved = false;
  if (l102Table != nullptr) {
    if (l102List != nullptr) {
      if (l102Table->task.status == "Completed") {
        completedPreserved = true;
      }
    }
  }
  checkTest(completedPreserved == true,
            "Completed task ID 102 preserved in both DLL and HashTable");

  // Verify MinHeap excludes Completed task ID 102 after reload
  MinHeap reloadHeap;
  reloadHeap.buildHeap(loadedList.getHead());
  checkTest(reloadHeap.getSize() == 2,
            "MinHeap excludes reloaded Completed task ID 102");

  // FILE TEST 5: Missing file handled safely
  cout << "\n--- File Test 5: Missing File ---\n";
  FileStorage missingStorage(missingFile);
  DoublyLinkedList missingList;
  HashTable missingTable;
  checkTest(missingStorage.loadTasks(missingList, missingTable) == false,
            "Missing file returns false safely");
  checkTest(missingList.isEmpty() == true, "List stays empty for missing file");

  // FILE TEST 6 & 7: Corrupted records & duplicate IDs
  cout << "\n--- File Tests 6-7: Corrupted Records & Duplicates ---\n";
  ofstream corruptOut(corruptFile);
  corruptOut << "\n";
  corruptOut << "201|Valid Task|ADS|2027-02-01|High|Pending\n";
  corruptOut << "bad_id|Bad ID|ADS|2027-02-01|High|Pending\n";
  corruptOut << "202|Too Few Fields|ADS\n";
  corruptOut << "203|Bad Date|OS|2026-02-29|Low|Pending\n";
  corruptOut << "201|Duplicate Task|DBMS|2027-02-05|Low|Pending\n";
  corruptOut << "204|Bad Priority|OS|2027-02-05|Urgent|Pending\n";
  corruptOut << "205|Second Valid|DBMS|2027-02-10|Medium|Completed\n";
  corruptOut.close();

  FileStorage corruptStorage(corruptFile);
  DoublyLinkedList cleanList;
  HashTable cleanTable;
  checkTest(corruptStorage.loadTasks(cleanList, cleanTable) == true,
            "Load file with corrupted lines succeeds without crashing");
  checkTest(cleanList.getSize() == 2,
            "Only the 2 valid unique tasks (201, 205) loaded");
  checkTest(taskHasName(cleanTable, 201, "Valid Task") == true,
            "First record for ID 201 kept over duplicate");
  checkTest(taskHasName(cleanTable, 205, "Second Valid") == true,
            "Valid task ID 205 loaded after corrupted lines");

  // FILE TEST 10: Modify a task, save again, reload
  cout << "\n--- File Test 10: Update, Save Again & Reload ---\n";
  Task mod103 = {
      103, "Deadlock Prevention Lab", "OS", "2027-01-20", "High", "Completed"};
  Node *node103 = loadedTable.searchTask(103);
  loadedList.updateTask(node103, mod103);
  checkTest(storage.saveTasks(loadedList) == true,
            "Save updated task list succeeds");

  DoublyLinkedList finalList;
  HashTable finalTable;
  storage.loadTasks(finalList, finalTable);
  Node *reloaded103 = finalTable.searchTask(103);
  bool updatedPersisted = false;
  if (reloaded103 != nullptr) {
    if (reloaded103->task.name == "Deadlock Prevention Lab") {
      if (reloaded103->task.priority == "High") {
        if (reloaded103->task.status == "Completed") {
          updatedPersisted = true;
        }
      }
    }
  }
  checkTest(updatedPersisted == true,
            "Updated task ID 103 persisted on reload");

  // Clean up temporary test files created by Stage 4 tests
  remove(testFile.c_str());
  remove(corruptFile.c_str());

  // Stage 5: TaskManager integration tests
  cout << "\n==============================================\n";
  cout << " StudyFlow - Stage 5 Task Manager Tests\n";
  cout << "==============================================\n";

  string managerTestFile = "data/test_manager_tasks.txt";
  remove(managerTestFile.c_str());

  TaskManager manager(managerTestFile);
  Task urgentTask;
  Task searchedTask;

  // MANAGER TEST 1: Startup load when file does not exist
  cout << "\n--- Manager Test 1: Startup Load (Missing File) ---\n";
  checkTest(manager.loadTasks() == false,
            "loadTasks returns false safely when file is missing");
  checkTest(manager.getTaskCount() == 0, "Initial task count is 0");
  checkTest(manager.getPendingCount() == 0, "Initial pending count is 0");
  checkTest(manager.getMostUrgentTask(urgentTask) == false,
            "No urgent task when empty");

  // MANAGER TEST 2: Add tasks and verify all structures sync
  cout << "\n--- Manager Test 2: Add Tasks & Synchronization ---\n";
  Task m1 = {501, "OS Notes", "OS", "2027-02-10", "Low", "Pending"};
  Task m2 = {502, "SQL Lab", "DBMS", "2027-02-05", "Medium", "Pending"};
  Task m3 = {503, "Graph Project", "ADS", "2027-02-08", "High", "Pending"};

  checkTest(manager.addTask(m1) == true, "Add task ID 501 (Low)");
  checkTest(manager.addTask(m2) == true, "Add task ID 502 (Medium)");
  checkTest(manager.addTask(m3) == true, "Add task ID 503 (High)");
  checkTest(manager.getTaskCount() == 3, "TaskManager total count is 3");
  checkTest(manager.getPendingCount() == 3, "TaskManager pending count is 3");
  checkTest(manager.getMostUrgentTask(urgentTask) == true,
            "getMostUrgentTask succeeds");
  checkTest(urgentTask.id == 503, "Most urgent task is High priority ID 503");

  // MANAGER TEST 3: Reject invalid & duplicate tasks
  cout << "\n--- Manager Test 3: Reject Invalid & Duplicate Tasks ---\n";
  Task mDup = {502, "Duplicate", "DBMS", "2027-02-01", "High", "Pending"};
  Task mInvalid = {504, "", "ADS", "2027-02-01", "High", "Pending"};
  checkTest(manager.addTask(mDup) == false, "Reject duplicate ID 502");
  checkTest(manager.addTask(mInvalid) == false, "Reject invalid blank name");
  checkTest(manager.getTaskCount() == 3, "Count stays 3 after rejections");

  // MANAGER TEST 4: Search existing & missing IDs
  cout << "\n--- Manager Test 4: Search Task ---\n";
  checkTest(manager.searchTask(502, searchedTask) == true,
            "Search finds existing ID 502");
  checkTest(searchedTask.name == "SQL Lab", "Searched task name matches");
  checkTest(manager.searchTask(999, searchedTask) == false,
            "Search returns false for missing ID 999");

  // MANAGER TEST 5: Update task and verify heap re-syncs
  cout << "\n--- Manager Test 5: Update Task & Heap Re-sync ---\n";
  Task m1Updated = {501,      "OS Kernel Project", "OS", "2027-02-01", "High",
                    "Pending"};
  checkTest(manager.updateTask(501, m1Updated) == true,
            "Update task ID 501 to High + earlier date");
  checkTest(manager.getMostUrgentTask(urgentTask) == true,
            "getMostUrgentTask succeeds after update");
  checkTest(urgentTask.id == 501, "Updated task ID 501 is now most urgent");

  // MANAGER TEST 6: Mark task Completed and verify heap excludes it
  cout << "\n--- Manager Test 6: Mark Completed & Exclude from Heap ---\n";
  checkTest(manager.markCompleted(501) == true, "Mark task ID 501 completed");
  checkTest(manager.getTaskCount() == 3, "Total task count remains 3");
  checkTest(manager.getPendingCount() == 2, "Pending heap count drops to 2");
  checkTest(manager.getMostUrgentTask(urgentTask) == true,
            "getMostUrgentTask succeeds for remaining pending tasks");
  checkTest(urgentTask.id == 503, "Next most urgent pending task is ID 503");

  // MANAGER TEST 7: Delete task and verify full sync
  cout << "\n--- Manager Test 7: Delete Task & Full Sync ---\n";
  checkTest(manager.deleteTask(503) == true, "Delete task ID 503");
  checkTest(manager.deleteTask(999) == false,
            "Deleting nonexistent ID 999 returns false");
  checkTest(manager.searchTask(503, searchedTask) == false,
            "Deleted task ID 503 is no longer searchable");
  checkTest(manager.getTaskCount() == 2, "Total task count is now 2");
  checkTest(manager.getPendingCount() == 1, "Pending heap count is now 1");
  checkTest(manager.getMostUrgentTask(urgentTask) == true,
            "Remaining pending task found");
  checkTest(urgentTask.id == 502, "Remaining pending task is ID 502");

  // Display remaining tasks and schedule
  manager.viewAllTasks();
  manager.displaySchedule();

  // MANAGER TEST 8: Persistence round-trip with a fresh TaskManager
  cout << "\n--- Manager Test 8: Reload Into Fresh TaskManager ---\n";
  TaskManager reloadedManager(managerTestFile);
  checkTest(reloadedManager.loadTasks() == true,
            "Fresh TaskManager loads saved tasks");
  checkTest(reloadedManager.getTaskCount() == 2,
            "Reloaded total task count is 2");
  checkTest(reloadedManager.getPendingCount() == 1,
            "Reloaded pending heap count is 1 (Completed 501 excluded)");
  checkTest(reloadedManager.searchTask(501, searchedTask) == true,
            "Reloaded Completed task ID 501 still present");
  checkTest(searchedTask.status == "Completed",
            "Reloaded ID 501 status is Completed");
  checkTest(reloadedManager.getMostUrgentTask(urgentTask) == true,
            "Reloaded manager has urgent task");
  checkTest(urgentTask.id == 502, "Reloaded urgent task is ID 502");

  // Clean up temporary Stage 5 test file
  remove(managerTestFile.c_str());

  // FINAL TEST SUMMARY

  cout << "\n==============================================\n";

  cout << "Tests Passed: " << testsPassed << "\n";

  cout << "Tests Failed: " << testsFailed << "\n";

  cout << "==============================================\n";

  if (testsFailed == 0) {
    cout << "All tests passed!\n";
    return 0;
  } else {
    cout << "Some tests failed!\n";
    return 1;
  }
}
