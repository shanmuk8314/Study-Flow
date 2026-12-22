#ifndef STUDYFLOW_FILE_STORAGE_CPP
#define STUDYFLOW_FILE_STORAGE_CPP

#include "interfaces.cpp"
#include "task.cpp"
#include "doubly_linked_list.cpp"
#include "hash_table.cpp"
#include <fstream>

FileStorage::FileStorage() { filePath = "data/tasks.txt"; }

FileStorage::FileStorage(string path) { filePath = path; }

string FileStorage::getFilePath() { return filePath; }

// Escape backslashes and pipe delimiters
string FileStorage::escapeField(string text) {
  string result = "";

  for (int i = 0; i < (int)text.length(); i++) {
    char ch = text[i];

    if (ch == '\r' || ch == '\n') {
      continue;
    }

    if (ch == '\\') {
      result = result + "\\\\";
    } else if (ch == '|') {
      result = result + "\\|";
    } else {
      result = result + ch;
    }
  }

  return result;
}

// Parse a positive integer string safely
bool FileStorage::parsePositiveInt(string text, int &value) {
  if (text.length() == 0) {
    return false;
  }

  long long number = 0;
  for (int i = 0; i < (int)text.length(); i++) {
    char ch = text[i];
    if (ch < '0' || ch > '9') {
      return false;
    }

    int digit = ch - '0';
    number = number * 10 + digit;

    if (number > 2147483647) {
      return false;
    }
  }

  if (number <= 0) {
    return false;
  }

  value = (int)number;
  return true;
}

// Split one record line into 6 fields and validate the Task
bool FileStorage::parseLine(string line, Task &task) {
  string fields[6];
  int fieldIndex = 0;
  string currentField = "";
  bool escaped = false;

  for (int i = 0; i < (int)line.length(); i++) {
    char ch = line[i];

    if (escaped == true) {
      if (ch == '\\' || ch == '|') {
        currentField = currentField + ch;
      } else {
        // Unknown escape sequence: preserve both characters safely
        currentField = currentField + '\\';
        currentField = currentField + ch;
      }
      escaped = false;
      continue;
    }

    if (ch == '\\') {
      escaped = true;
      continue;
    }

    if (ch == '|') {
      if (fieldIndex >= 5) {
        // More than 6 fields -> corrupted record
        return false;
      }
      fields[fieldIndex] = currentField;
      fieldIndex = fieldIndex + 1;
      currentField = "";
      continue;
    }

    currentField = currentField + ch;
  }

  // Trailing backslash means malformed line
  if (escaped == true) {
    return false;
  }

  // Store the final (6th) field
  if (fieldIndex != 5) {
    // Fewer than 6 fields -> corrupted record
    return false;
  }
  fields[5] = currentField;

  int parsedId = 0;
  bool validId = parsePositiveInt(fields[0], parsedId);
  if (validId == false) {
    return false;
  }

  Task candidate;
  candidate.id = parsedId;
  candidate.name = fields[1];
  candidate.subject = fields[2];
  candidate.deadline = fields[3];
  candidate.priority = fields[4];
  candidate.status = fields[5];

  string errorMessage = "";
  bool validTask = isValidTask(candidate, errorMessage);
  if (validTask == false) {
    return false;
  }

  task = candidate;
  return true;
}

bool FileStorage::saveTasks(DoublyLinkedList &list) {
  ofstream outputFile(filePath);
  if (outputFile.is_open() == false) {
    cout << "[FileStorage Error] Could not open file for writing: " << filePath
         << "\n";
    return false;
  }

  Node *current = list.getHead();
  while (current != nullptr) {
    Task t = current->task;
    outputFile << t.id << "|" << escapeField(t.name) << "|"
               << escapeField(t.subject) << "|" << t.deadline << "|"
               << t.priority << "|" << t.status << "\n";
    current = current->next;
  }

  outputFile.close();
  return true;
}

bool FileStorage::loadTasks(DoublyLinkedList &list, HashTable &table) {
  ifstream inputFile(filePath);
  if (inputFile.is_open() == false) {
    cout << "[FileStorage Info] File not found or could not be opened: "
         << filePath << "\n";
    return false;
  }

  string line = "";
  int lineNumber = 0;

  while (getline(inputFile, line)) {
    lineNumber = lineNumber + 1;

    // Remove trailing '\r' if the file uses Windows CRLF line endings
    if (line.length() > 0) {
      if (line[line.length() - 1] == '\r') {
        line.pop_back();
      }
    }

    // Skip blank lines safely
    if (isBlankText(line) == true) {
      continue;
    }

    Task task;
    bool parsed = parseLine(line, task);
    if (parsed == false) {
      cout << "[FileStorage Warning] Skipping corrupted line " << lineNumber
           << ".\n";
      continue;
    }

    // Reject duplicate IDs
    Node *existing = table.searchTask(task.id);
    if (existing != nullptr) {
      cout << "[FileStorage Warning] Skipping duplicate ID " << task.id
           << " on line " << lineNumber << ".\n";
      continue;
    }

    Node *newNode = list.insertTask(task);
    if (newNode == nullptr) {
      continue;
    }

    bool inserted = table.insertTask(task.id, newNode);
    if (inserted == false) {
      // Roll back DLL node so both data structures remain in sync
      list.deleteNode(newNode);
      continue;
    }
  }

  inputFile.close();
  return true;
}

#endif // STUDYFLOW_FILE_STORAGE_CPP
