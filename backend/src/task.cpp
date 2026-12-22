#ifndef STUDYFLOW_TASK_CPP
#define STUDYFLOW_TASK_CPP

#include "interfaces.cpp"

// Return true if text is empty or whitespace only
bool isBlankText(string text) {
  for (int i = 0; i < (int)text.length(); i++) {
    char ch = text[i];
    if (ch != ' ' && ch != '\t' && ch != '\n' && ch != '\r') {
      return false;
    }
  }
  return true;
}

bool isLeapYear(int year) {
  if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
    return true;
  }
  return false;
}

int getDaysInMonth(int year, int month) {
  if (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 ||
      month == 10 || month == 12) {
    return 31;
  }

  if (month == 4 || month == 6 || month == 9 || month == 11) {
    return 30;
  }

  if (month == 2) {
    if (isLeapYear(year)) {
      return 29;
    } else {
      return 28;
    }
  }

  return 0;
}

bool isValidDate(string date) {
  // Expected format: YYYY-MM-DD (exactly 10 characters)
  if (date.length() != 10) {
    return false;
  }

  if (date[4] != '-' || date[7] != '-') {
    return false;
  }

  // Every character except the two dashes must be a digit '0' to '9'
  for (int i = 0; i < 10; i++) {
    if (i == 4 || i == 7) {
      continue;
    }

    char ch = date[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
  }

  int year = stoi(date.substr(0, 4));
  int month = stoi(date.substr(5, 2));
  int day = stoi(date.substr(8, 2));

  if (year < 1900 || year > 2100) {
    return false;
  }

  if (month < 1 || month > 12) {
    return false;
  }

  int maxDay = getDaysInMonth(year, month);
  if (day < 1 || day > maxDay) {
    return false;
  }

  return true;
}

bool isValidPriority(string priority) {
  if (priority == "High" || priority == "Medium" || priority == "Low") {
    return true;
  }
  return false;
}

bool isValidStatus(string status) {
  if (status == "Pending" || status == "Completed") {
    return true;
  }
  return false;
}

bool isValidTask(Task task, string &errorMessage) {
  if (task.id <= 0) {
    errorMessage = "Task ID must be a positive integer.";
    return false;
  }

  if (isBlankText(task.name)) {
    errorMessage = "Task name must not be empty.";
    return false;
  }

  if (isBlankText(task.subject)) {
    errorMessage = "Subject must not be empty.";
    return false;
  }

  if (!isValidDate(task.deadline)) {
    errorMessage = "Deadline must be a valid date in YYYY-MM-DD format.";
    return false;
  }

  if (!isValidPriority(task.priority)) {
    errorMessage = "Priority must be High, Medium, or Low.";
    return false;
  }

  if (!isValidStatus(task.status)) {
    errorMessage = "Status must be Pending or Completed.";
    return false;
  }

  errorMessage = "";
  return true;
}

void printTask(Task task) {
  cout << "ID: " << task.id << " | Name: " << task.name
       << " | Subject: " << task.subject << " | Deadline: " << task.deadline
       << " | Priority: " << task.priority << " | Status: " << task.status
       << "\n";
}

#endif // STUDYFLOW_TASK_CPP
