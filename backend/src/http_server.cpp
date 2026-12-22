#ifndef STUDYFLOW_HTTP_SERVER_CPP
#define STUDYFLOW_HTTP_SERVER_CPP

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

#include <fstream>
#include <iostream>
#include <string>

#include "interfaces.cpp"
#include "task_manager.cpp"

HttpServer::HttpServer(TaskManager *taskManager, int serverPort) {
  manager = taskManager;
  port = serverPort;
}

// Escape special characters for JSON string values
std::string HttpServer::escapeJson(std::string text) {
  std::string result = "";

  for (int i = 0; i < (int)text.length(); i++) {
    char ch = text[i];

    if (ch == '\\') {
      result = result + "\\\\";
    } else if (ch == '"') {
      result = result + "\\\"";
    } else if (ch == '\n') {
      result = result + "\\n";
    } else if (ch == '\r') {
      result = result + "\\r";
    } else if (ch == '\t') {
      result = result + "\\t";
    } else if ((unsigned char)ch < 32) {
      // Skip other non-printable control characters
      continue;
    } else {
      result = result + ch;
    }
  }

  return result;
}

std::string HttpServer::taskToJson(Task task) {
  std::string json = "{";
  json = json + "\"id\":" + std::to_string(task.id) + ",";
  json = json + "\"name\":\"" + escapeJson(task.name) + "\",";
  json = json + "\"subject\":\"" + escapeJson(task.subject) + "\",";
  json = json + "\"deadline\":\"" + escapeJson(task.deadline) + "\",";
  json = json + "\"priority\":\"" + escapeJson(task.priority) + "\",";
  json = json + "\"status\":\"" + escapeJson(task.status) + "\"";
  json = json + "}";
  return json;
}

std::string HttpServer::taskArrayToJson(Task tasks[], int count,
                                        std::string arrayName) {
  std::string json = "{\"" + arrayName + "\":[";

  for (int i = 0; i < count; i++) {
    if (i > 0) {
      json = json + ",";
    }
    json = json + taskToJson(tasks[i]);
  }

  json = json + "]}";
  return json;
}

// Read a JSON string value for a given key
bool HttpServer::extractJsonString(std::string body, std::string key,
                                   std::string &value) {
  int len = (int)body.length();
  int i = 0;

  while (i < len) {
    if (body[i] != '"') {
      i = i + 1;
      continue;
    }

    // Read a quoted token
    i = i + 1;
    std::string token = "";
    bool closed = false;

    while (i < len) {
      char ch = body[i];
      if (ch == '\\') {
        i = i + 1;
        if (i >= len) {
          return false;
        }
        char nextCh = body[i];
        if (nextCh == '"' || nextCh == '\\' || nextCh == '/') {
          token = token + nextCh;
        } else if (nextCh == 'n') {
          token = token + '\n';
        } else if (nextCh == 'r') {
          token = token + '\r';
        } else if (nextCh == 't') {
          token = token + '\t';
        } else {
          token = token + nextCh;
        }
        i = i + 1;
      } else if (ch == '"') {
        closed = true;
        i = i + 1;
        break;
      } else {
        token = token + ch;
        i = i + 1;
      }
    }

    if (closed == false) {
      return false;
    }

    // Skip whitespace after the quoted token to check for ':'
    int pos = i;
    while (pos < len && (body[pos] == ' ' || body[pos] == '\t' ||
                         body[pos] == '\n' || body[pos] == '\r')) {
      pos = pos + 1;
    }

    if (pos < len && body[pos] == ':' && token == key) {
      pos = pos + 1;
      while (pos < len && (body[pos] == ' ' || body[pos] == '\t' ||
                           body[pos] == '\n' || body[pos] == '\r')) {
        pos = pos + 1;
      }

      if (pos >= len || body[pos] != '"') {
        return false;
      }

      // Read the value string
      pos = pos + 1;
      std::string extracted = "";
      while (pos < len) {
        char ch = body[pos];
        if (ch == '\\') {
          pos = pos + 1;
          if (pos >= len) {
            return false;
          }
          char nextCh = body[pos];
          if (nextCh == '"' || nextCh == '\\' || nextCh == '/') {
            extracted = extracted + nextCh;
          } else if (nextCh == 'n') {
            extracted = extracted + '\n';
          } else if (nextCh == 'r') {
            extracted = extracted + '\r';
          } else if (nextCh == 't') {
            extracted = extracted + '\t';
          } else {
            extracted = extracted + nextCh;
          }
          pos = pos + 1;
        } else if (ch == '"') {
          value = extracted;
          return true;
        } else {
          extracted = extracted + ch;
          pos = pos + 1;
        }
      }

      return false;
    }
  }

  return false;
}

// Read a positive integer JSON value for a given key
bool HttpServer::extractJsonInt(std::string body, std::string key, int &value) {
  int len = (int)body.length();
  int i = 0;

  while (i < len) {
    if (body[i] != '"') {
      i = i + 1;
      continue;
    }

    i = i + 1;
    std::string token = "";
    bool closed = false;

    while (i < len) {
      char ch = body[i];
      if (ch == '\\') {
        i = i + 1;
        if (i >= len) {
          return false;
        }
        token = token + body[i];
        i = i + 1;
      } else if (ch == '"') {
        closed = true;
        i = i + 1;
        break;
      } else {
        token = token + ch;
        i = i + 1;
      }
    }

    if (closed == false) {
      return false;
    }

    int pos = i;
    while (pos < len && (body[pos] == ' ' || body[pos] == '\t' ||
                         body[pos] == '\n' || body[pos] == '\r')) {
      pos = pos + 1;
    }

    if (pos < len && body[pos] == ':' && token == key) {
      pos = pos + 1;
      while (pos < len && (body[pos] == ' ' || body[pos] == '\t' ||
                           body[pos] == '\n' || body[pos] == '\r')) {
        pos = pos + 1;
      }

      std::string numText = "";
      while (pos < len && body[pos] >= '0' && body[pos] <= '9') {
        numText = numText + body[pos];
        pos = pos + 1;
      }

      return parsePositiveIntText(numText, value);
    }
  }

  return false;
}

bool HttpServer::parsePositiveIntText(std::string text, int &value) {
  if (text.length() == 0) {
    return false;
  }

  long long number = 0;
  for (int i = 0; i < (int)text.length(); i++) {
    char ch = text[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    number = number * 10 + (ch - '0');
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

bool HttpServer::parseTaskFromJson(std::string body, Task &task,
                                   bool requireId) {
  if (requireId == true) {
    int parsedId = 0;
    if (extractJsonInt(body, "id", parsedId) == false) {
      return false;
    }
    task.id = parsedId;
  }

  std::string name = "";
  std::string subject = "";
  std::string deadline = "";
  std::string priority = "";

  if (extractJsonString(body, "name", name) == false) {
    return false;
  }
  if (extractJsonString(body, "subject", subject) == false) {
    return false;
  }
  if (extractJsonString(body, "deadline", deadline) == false) {
    return false;
  }
  if (extractJsonString(body, "priority", priority) == false) {
    return false;
  }

  task.name = name;
  task.subject = subject;
  task.deadline = deadline;
  task.priority = priority;

  std::string status = "";
  if (extractJsonString(body, "status", status) == true) {
    task.status = status;
  } else {
    task.status = "Pending";
  }

  return true;
}

std::string HttpServer::getContentType(std::string path) {
  if (path == "/css/style.css") {
    return "text/css; charset=utf-8";
  }
  if (path == "/js/script.js") {
    return "application/javascript; charset=utf-8";
  }
  return "text/html; charset=utf-8";
}

// Serve allowlisted frontend files and block directory traversal
bool HttpServer::readStaticFile(std::string urlPath, std::string &content,
                                std::string &contentType) {
  // Block any traversal or backslash tricks
  if (urlPath.find("..") != std::string::npos ||
      urlPath.find('\\') != std::string::npos ||
      urlPath.find('\0') != std::string::npos) {
    return false;
  }

  std::string filePath = "";
  if (urlPath == "/" || urlPath == "/index.html") {
    filePath = "../frontend/index.html";
    contentType = "text/html; charset=utf-8";
  } else if (urlPath == "/css/style.css") {
    filePath = "../frontend/css/style.css";
    contentType = "text/css; charset=utf-8";
  } else if (urlPath == "/js/script.js") {
    filePath = "../frontend/js/script.js";
    contentType = "application/javascript; charset=utf-8";
  } else {
    return false;
  }

  std::ifstream file(filePath, std::ios::binary);
  if (file.is_open() == false) {
    return false;
  }

  std::string result = "";
  char ch;
  while (file.get(ch)) {
    result = result + ch;
  }
  file.close();

  content = result;
  return true;
}

std::string HttpServer::buildHttpResponse(int statusCode,
                                          std::string statusText,
                                          std::string contentType,
                                          std::string body) {
  std::string response = "HTTP/1.1 " + std::to_string(statusCode) + " " +
                         statusText + "\r\n";
  response = response + "Content-Type: " + contentType + "\r\n";
  response =
      response + "Content-Length: " + std::to_string(body.length()) + "\r\n";
  response = response + "Connection: close\r\n\r\n";
  response = response + body;
  return response;
}

void HttpServer::handleRequest(std::string rawRequest,
                               std::string &rawResponse) {
  int headerEnd = (int)rawRequest.find("\r\n\r\n");
  if (headerEnd < 0) {
    rawResponse = buildHttpResponse(400, "Bad Request", "application/json",
                                    "{\"error\":\"Malformed HTTP request.\"}");
    return;
  }

  int firstLineEnd = (int)rawRequest.find("\r\n");
  std::string requestLine = rawRequest.substr(0, firstLineEnd);

  int firstSpace = (int)requestLine.find(' ');
  int secondSpace = (int)requestLine.find(' ', firstSpace + 1);
  if (firstSpace < 0 || secondSpace < 0) {
    rawResponse = buildHttpResponse(400, "Bad Request", "application/json",
                                    "{\"error\":\"Invalid request line.\"}");
    return;
  }

  std::string method = requestLine.substr(0, firstSpace);
  std::string path =
      requestLine.substr(firstSpace + 1, secondSpace - firstSpace - 1);

  // Strip optional query string (e.g. ?t=123)
  int queryPos = (int)path.find('?');
  if (queryPos >= 0) {
    path = path.substr(0, queryPos);
  }

  std::string body = rawRequest.substr(headerEnd + 4);

  // 1. GET /api/stats
  if (method == "GET" && path == "/api/stats") {
    std::string json = "{";
    json = json + "\"total\":" + std::to_string(manager->getTaskCount()) + ",";
    json =
        json + "\"pending\":" + std::to_string(manager->getPendingCount()) + ",";
    json =
        json + "\"completed\":" + std::to_string(manager->getCompletedCount());
    json = json + "}";
    rawResponse = buildHttpResponse(200, "OK", "application/json", json);
    return;
  }

  // 2. GET /api/tasks
  if (method == "GET" && path == "/api/tasks") {
    Task tasks[HEAP_SIZE];
    int count = manager->getAllTasks(tasks, HEAP_SIZE);
    std::string json = taskArrayToJson(tasks, count, "tasks");
    rawResponse = buildHttpResponse(200, "OK", "application/json", json);
    return;
  }

  // 3. GET /api/schedule
  if (method == "GET" && path == "/api/schedule") {
    Task tasks[HEAP_SIZE];
    int count = manager->getScheduleTasks(tasks, HEAP_SIZE);
    std::string json = taskArrayToJson(tasks, count, "schedule");
    rawResponse = buildHttpResponse(200, "OK", "application/json", json);
    return;
  }

  // 4. POST /api/tasks
  if (method == "POST" && path == "/api/tasks") {
    Task task;
    if (parseTaskFromJson(body, task, true) == false) {
      rawResponse = buildHttpResponse(
          400, "Bad Request", "application/json",
          "{\"error\":\"Invalid JSON or missing required task fields.\"}");
      return;
    }

    std::string errorMessage = "";
    if (isValidTask(task, errorMessage) == false) {
      rawResponse = buildHttpResponse(400, "Bad Request", "application/json",
                                      "{\"error\":\"" +
                                          escapeJson(errorMessage) + "\"}");
      return;
    }

    Task existing;
    if (manager->searchTask(task.id, existing) == true) {
      rawResponse = buildHttpResponse(
          400, "Bad Request", "application/json",
          "{\"error\":\"A task with this ID already exists.\"}");
      return;
    }

    if (manager->addTask(task) == false) {
      rawResponse = buildHttpResponse(400, "Bad Request", "application/json",
                                      "{\"error\":\"Failed to add task.\"}");
      return;
    }

    std::string json = "{\"message\":\"Task added successfully.\",\"task\":" +
                       taskToJson(task) + "}";
    rawResponse = buildHttpResponse(201, "Created", "application/json", json);
    return;
  }

  // 5. Routes starting with /api/tasks/{id}
  std::string prefix = "/api/tasks/";
  if (path.length() > prefix.length() &&
      path.substr(0, prefix.length()) == prefix) {
    std::string rest = path.substr(prefix.length());

    // Check for PATCH /api/tasks/{id}/complete
    std::string completeSuffix = "/complete";
    if (method == "PATCH" && rest.length() > completeSuffix.length() &&
        rest.substr(rest.length() - completeSuffix.length()) ==
            completeSuffix) {
      std::string idText =
          rest.substr(0, rest.length() - completeSuffix.length());
      int id = 0;
      if (parsePositiveIntText(idText, id) == false) {
        rawResponse = buildHttpResponse(400, "Bad Request", "application/json",
                                        "{\"error\":\"Invalid task ID.\"}");
        return;
      }

      if (manager->markCompleted(id) == false) {
        rawResponse = buildHttpResponse(404, "Not Found", "application/json",
                                        "{\"error\":\"Task not found.\"}");
        return;
      }

      rawResponse = buildHttpResponse(
          200, "OK", "application/json",
          "{\"message\":\"Task marked as completed.\"}");
      return;
    }

    // Parse {id}
    int id = 0;
    if (parsePositiveIntText(rest, id) == false) {
      rawResponse = buildHttpResponse(400, "Bad Request", "application/json",
                                      "{\"error\":\"Invalid task ID.\"}");
      return;
    }

    // GET /api/tasks/{id}
    if (method == "GET") {
      Task found;
      if (manager->searchTask(id, found) == false) {
        rawResponse = buildHttpResponse(404, "Not Found", "application/json",
                                        "{\"error\":\"Task not found.\"}");
        return;
      }

      rawResponse = buildHttpResponse(200, "OK", "application/json",
                                      "{\"task\":" + taskToJson(found) + "}");
      return;
    }

    // PUT /api/tasks/{id}
    if (method == "PUT") {
      Task existing;
      if (manager->searchTask(id, existing) == false) {
        rawResponse = buildHttpResponse(404, "Not Found", "application/json",
                                        "{\"error\":\"Task not found.\"}");
        return;
      }

      Task updated;
      updated.id = id;
      if (parseTaskFromJson(body, updated, false) == false) {
        rawResponse = buildHttpResponse(
            400, "Bad Request", "application/json",
            "{\"error\":\"Invalid JSON or missing task fields.\"}");
        return;
      }

      // Preserve existing status if not supplied
      std::string statusCheck = "";
      if (extractJsonString(body, "status", statusCheck) == false) {
        updated.status = existing.status;
      }

      std::string errorMessage = "";
      if (isValidTask(updated, errorMessage) == false) {
        rawResponse = buildHttpResponse(
            400, "Bad Request", "application/json",
            "{\"error\":\"" + escapeJson(errorMessage) + "\"}");
        return;
      }

      if (manager->updateTask(id, updated) == false) {
        rawResponse = buildHttpResponse(
            400, "Bad Request", "application/json",
            "{\"error\":\"Failed to update task.\"}");
        return;
      }

      rawResponse = buildHttpResponse(
          200, "OK", "application/json",
          "{\"message\":\"Task updated successfully.\"}");
      return;
    }

    // DELETE /api/tasks/{id}
    if (method == "DELETE") {
      if (manager->deleteTask(id) == false) {
        rawResponse = buildHttpResponse(404, "Not Found", "application/json",
                                        "{\"error\":\"Task not found.\"}");
        return;
      }

      rawResponse = buildHttpResponse(
          200, "OK", "application/json",
          "{\"message\":\"Task deleted successfully.\"}");
      return;
    }
  }

  // 6. Static frontend files (same origin)
  if (method == "GET") {
    std::string fileContent = "";
    std::string contentType = "";
    if (readStaticFile(path, fileContent, contentType) == true) {
      rawResponse = buildHttpResponse(200, "OK", contentType, fileContent);
      return;
    }
  }

  rawResponse = buildHttpResponse(404, "Not Found", "application/json",
                                  "{\"error\":\"Route or file not found.\"}");
}

// Parse Content-Length from HTTP headers
static int extractContentLength(std::string headers) {
  std::string lower = "";
  for (int i = 0; i < (int)headers.length(); i++) {
    char ch = headers[i];
    if (ch >= 'A' && ch <= 'Z') {
      lower = lower + (char)(ch + 32);
    } else {
      lower = lower + ch;
    }
  }

  int pos = (int)lower.find("content-length:");
  if (pos < 0) {
    return 0;
  }

  pos = pos + 15;
  while (pos < (int)lower.length() &&
         (lower[pos] == ' ' || lower[pos] == '\t')) {
    pos = pos + 1;
  }

  int lengthValue = 0;
  while (pos < (int)lower.length() && lower[pos] >= '0' && lower[pos] <= '9') {
    lengthValue = lengthValue * 10 + (lower[pos] - '0');
    if (lengthValue > 1048576) {
      return 1048576;
    }
    pos = pos + 1;
  }

  return lengthValue;
}

bool HttpServer::start() {
  WSADATA wsaData;
  if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
    std::cout << "[HttpServer Error] WSAStartup failed.\n";
    return false;
  }

  SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (serverSocket == INVALID_SOCKET) {
    std::cout << "[HttpServer Error] Could not create socket.\n";
    WSACleanup();
    return false;
  }

  int reuse = 1;
  setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char *)&reuse,
             sizeof(reuse));

  sockaddr_in serverAddr;
  serverAddr.sin_family = AF_INET;
  serverAddr.sin_port = htons((u_short)port);
  inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

  if (bind(serverSocket, (sockaddr *)&serverAddr, sizeof(serverAddr)) ==
      SOCKET_ERROR) {
    std::cout << "[HttpServer Error] Failed to bind to 127.0.0.1:" << port
              << "\n";
    closesocket(serverSocket);
    WSACleanup();
    return false;
  }

  if (listen(serverSocket, 10) == SOCKET_ERROR) {
    std::cout << "[HttpServer Error] Listen failed.\n";
    closesocket(serverSocket);
    WSACleanup();
    return false;
  }

  std::cout << "==============================================\n";
  std::cout << " StudyFlow HTTP Server running at:\n";
  std::cout << " http://127.0.0.1:" << port << "\n";
  std::cout << " Press Ctrl+C in this terminal to stop.\n";
  std::cout << "==============================================\n";

  while (true) {
    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
    if (clientSocket == INVALID_SOCKET) {
      continue;
    }

    std::string rawRequest = "";
    char buffer[4096];
    int headerEnd = -1;
    int expectedTotal = -1;

    while (true) {
      int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
      if (bytesReceived <= 0) {
        break;
      }

      rawRequest.append(buffer, bytesReceived);

      if (headerEnd < 0) {
        int found = (int)rawRequest.find("\r\n\r\n");
        if (found >= 0) {
          headerEnd = found;
          std::string headers = rawRequest.substr(0, headerEnd);
          int contentLength = extractContentLength(headers);
          expectedTotal = headerEnd + 4 + contentLength;
        }
      }

      if (expectedTotal >= 0 && (int)rawRequest.length() >= expectedTotal) {
        break;
      }

      if (rawRequest.length() > 1048576) {
        break;
      }
    }

    if (rawRequest.length() > 0) {
      std::string rawResponse = "";
      handleRequest(rawRequest, rawResponse);

      int totalSent = 0;
      int totalLen = (int)rawResponse.length();
      while (totalSent < totalLen) {
        int sent = send(clientSocket, rawResponse.c_str() + totalSent,
                        totalLen - totalSent, 0);
        if (sent <= 0) {
          break;
        }
        totalSent = totalSent + sent;
      }
    }

    closesocket(clientSocket);
  }

  closesocket(serverSocket);
  WSACleanup();
  return true;
}

#endif // STUDYFLOW_HTTP_SERVER_CPP
