#ifndef STUDYFLOW_INTERFACES_CPP
#define STUDYFLOW_INTERFACES_CPP

#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;
const int HEAP_SIZE = 1000;

struct Task {
  int id = 0;
  string name;
  string subject;
  string deadline;           // YYYY-MM-DD
  string priority;           // High, Medium, or Low
  string status = "Pending"; // Pending or Completed
};

struct Node {
  Task task;
  Node *prev;
  Node *next;

  Node(Task t) {
    task = t;
    prev = nullptr;
    next = nullptr;
  }
};

// Task validation and display
bool isValidDate(string date);
bool isValidPriority(string priority);
bool isValidStatus(string status);
bool isValidTask(Task task, string &errorMessage);
void printTask(Task task);

// Doubly Linked List (owns all Task Node* allocations)
class DoublyLinkedList {
private:
  Node *head;
  Node *tail;
  int count;

public:
  DoublyLinkedList();
  ~DoublyLinkedList();

  // Prevent shallow copies that could double-free nodes
  DoublyLinkedList(const DoublyLinkedList &) = delete;
  DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

  Node *insertTask(Task task);
  bool deleteNode(Node *target);
  Node *searchById(int id);
  bool updateTask(Node *target, Task updatedTask);

  void displayForward();
  void displayBackward();

  Node *getHead();
  Node *getTail();
  bool isEmpty();
  int getSize();
};

// Hash Table using Separate Chaining (stores non-owning Node* pointers)
class HashTable {
private:
  struct Entry {
    int id;
    Node *taskNode;
    Entry *next;

    Entry(int key, Node *node) {
      id = key;
      taskNode = node;
      next = nullptr;
    }
  };

  Entry *buckets[TABLE_SIZE];

  int hashFunction(int id);

public:
  HashTable();
  ~HashTable();

  // Prevent shallow copies that could double-free entries
  HashTable(const HashTable &) = delete;
  HashTable &operator=(const HashTable &) = delete;

  bool insertTask(int id, Node *taskNode);
  Node *searchTask(int id);
  bool deleteTask(int id);

  void displayBuckets();
};

// Binary Min-Heap for Pending tasks (Priority -> Deadline -> ID)
class MinHeap {

private:
  Task heap[HEAP_SIZE];

  int size;

  int getPriorityValue(string priority);

  bool comesBefore(Task first, Task second);

  void heapifyUp(int index);

  void heapifyDown(int index);

public:
  MinHeap();

  void clear();

  bool isEmpty();

  int getSize();

  bool insertTask(Task task);

  bool getTop(Task &task);

  bool extractMin(Task &task);

  void buildHeap(Node *head);

  void displaySchedule();

  int copySorted(Task outTasks[], int maxTasks);
};

// Local text file storage (pipe-delimited)
class FileStorage {

private:
  string filePath;

  string escapeField(string text);

  bool parsePositiveInt(string text, int &value);

  bool parseLine(string line, Task &task);

public:
  FileStorage();

  FileStorage(string path);

  string getFilePath();

  bool saveTasks(DoublyLinkedList &list);

  bool loadTasks(DoublyLinkedList &list, HashTable &table);
};

// Coordinates DoublyLinkedList, HashTable, MinHeap, and FileStorage
class TaskManager {

private:
  DoublyLinkedList taskList;

  HashTable taskTable;

  MinHeap taskHeap;

  FileStorage storage;

  void syncHeap();

public:
  TaskManager();

  TaskManager(string storagePath);

  // Prevent shallow copies of internal structures
  TaskManager(const TaskManager &) = delete;
  TaskManager &operator=(const TaskManager &) = delete;

  bool loadTasks();

  bool saveTasks();

  bool addTask(Task task);

  void viewAllTasks();

  void viewAllTasksBackward();

  bool searchTask(int id, Task &foundTask);

  bool updateTask(int id, Task updatedTask);

  bool deleteTask(int id);

  bool markCompleted(int id);

  void displaySchedule();

  bool getMostUrgentTask(Task &task);

  int getTaskCount();

  int getPendingCount();

  int getCompletedCount();

  int getAllTasks(Task outTasks[], int maxTasks);

  int getScheduleTasks(Task outTasks[], int maxTasks);
};

// Local Winsock HTTP server on 127.0.0.1:8080
class HttpServer {

private:
  TaskManager *manager;

  int port;

  string escapeJson(string text);

  string taskToJson(Task task);

  string taskArrayToJson(Task tasks[], int count, string arrayName);

  bool extractJsonString(string body, string key, string &value);

  bool extractJsonInt(string body, string key, int &value);

  bool parseTaskFromJson(string body, Task &task, bool requireId);

  bool parsePositiveIntText(string text, int &value);

  string getContentType(string path);

  bool readStaticFile(string urlPath, string &content, string &contentType);

  string buildHttpResponse(int statusCode, string statusText,
                           string contentType, string body);

  void handleRequest(string rawRequest, string &rawResponse);

public:
  HttpServer(TaskManager *taskManager, int serverPort);

  bool start();
};

#endif // STUDYFLOW_INTERFACES_CPP
