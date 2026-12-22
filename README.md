# StudyFlow

**Smart Study Planner & Deadline Manager**

StudyFlow is a full-stack academic Advanced Data Structures (ADS) project built with a custom **C++17** backend and a **plain HTML5, CSS3, and Vanilla JavaScript** dashboard. Instead of relying on STL containers (`std::list`, `std::unordered_map`, `std::priority_queue`) or external frameworks, StudyFlow implements its core data structures manually and exposes them through a local Windows Winsock HTTP/JSON server.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square)
![CMake](https://img.shields.io/badge/CMake-3.20%2B-064F8C?style=flat-square)
![Build](https://img.shields.io/badge/Build-Ninja%20%2B%20GCC-4B5563?style=flat-square)
![Frontend](https://img.shields.io/badge/Frontend-HTML%20%7C%20CSS%20%7C%20JS-2563EB?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20(Winsock)-0078D6?style=flat-square)

---

## Table of Contents

- [About the Project](#about-the-project)
- [Features](#features)
- [Technologies Used](#technologies-used)
- [Data Structures](#data-structures)
- [Project Architecture](#project-architecture)
- [Project Structure](#project-structure)
- [Prerequisites and Software Installation](#prerequisites-and-software-installation)
- [MSYS2 UCRT64 Setup (Required Compiler Environment)](#msys2-ucrt64-setup-required-compiler-environment)
- [Clone, Build, and Run StudyFlow](#clone-build-and-run-studyflow)
- [Troubleshooting](#troubleshooting)
- [Important Notes for Teammates](#important-notes-for-teammates)
- [How It Works](#how-it-works)
- [Testing](#testing)
- [Team Contributions](#team-contributions)
- [Future Improvements](#future-improvements)
- [Fresh-Laptop Teammate Checklist](#fresh-laptop-teammate-checklist)
- [License](#license)

---

## About the Project

Students often juggle overlapping assignments, lab submissions, and exam revisions across multiple subjects. **StudyFlow** helps organize those study tasks by tracking deadlines, validating task details, and automatically prioritizing what needs attention next.

### Why These Data Structures Were Selected

- **Doubly Linked List** – Acts as the primary owner of all task records, supporting forward/backward traversal and $O(1)$ node removal when given a node pointer.
- **Hash Table (Separate Chaining)** – Provides fast $O(1)$ average-time lookup by unique task ID and prevents duplicate IDs without scanning the entire list.
- **Binary Min-Heap** – Orders pending tasks by urgency so the most critical task is always at the root, while excluding completed tasks.

### How the C++ Backend Connects to the Browser

The C++ backend includes a lightweight, single-threaded **Windows Winsock HTTP/1.1 server** (`http_server.cpp`) bound to `127.0.0.1:8080`. It serves the static frontend (`index.html`, `css/style.css`, `js/script.js`) on the same origin and handles JSON API requests routed to `TaskManager`. The browser communicates with the backend using standard `fetch()` calls.

---

## Features

- **Task Creation** – Add tasks with positive unique ID, name, subject, `YYYY-MM-DD` deadline (including leap-year validation), and priority (`High`, `Medium`, `Low`).
- **Search by ID** – Fast lookup using the custom Hash Table.
- **Update & Delete Tasks** – Edit task details in place (with ID locked) or delete tasks safely across all structures.
- **Mark Tasks Completed** – Transitions a task from `Pending` to `Completed` and removes it from the active Min-Heap schedule.
- **Priority-Based Scheduling** – Displays pending tasks in strict urgency order from the Min-Heap.
- **Persistent Local Storage** – Automatically saves and loads tasks using pipe-delimited records in `backend/data/tasks.txt` (with escaping for special characters).
- **Dashboard Summary Statistics** – Live counts for Total, Pending, and Completed tasks.
- **Single-Page Browser UI** – Responsive dashboard built with plain HTML5, CSS3, and Vanilla JavaScript.

---

## Technologies Used

| Layer | Technology |
| :--- | :--- |
| **Backend Language** | C++17 (`CMAKE_CXX_STANDARD 17`) |
| **Networking** | Windows Winsock (`ws2_32`) |
| **Storage** | Local plain-text file storage (`<fstream>`) |
| **Build System** | CMake (3.20+) with Ninja generator |
| **Compiler** | GCC / G++ (MSYS2 UCRT64) |
| **Frontend** | HTML5, CSS3, Vanilla JavaScript (`fetch()`) |

---

## Data Structures

All three core data structures are implemented manually without STL container replacements (`std::list`, `std::unordered_map`, `std::priority_queue`).

### 1. Doubly Linked List (`backend/src/doubly_linked_list.cpp`)
Owns all dynamically allocated `Node` objects (`Task`, `prev`, `next`). Other modules may hold pointers to these nodes but never delete them.

| Operation | Time Complexity | Notes |
| :--- | :---: | :--- |
| `insertTask(task)` | $O(1)$ | Appends a validated node at `tail`. |
| `deleteNode(Node *target)` | $O(1)$ | Unlinks and frees the node directly via `prev`/`next`. |
| `searchById(int id)` | $O(n)$ | Linear scan used for independent verification. |
| `updateTask(Node *target, task)` | $O(1)$ | Validates and updates fields in place; preserves `id`. |
| `displayForward()` / `displayBackward()` | $O(n)$ | Traverses `head → tail` or `tail → head`. |

### 2. Hash Table with Separate Chaining (`backend/src/hash_table.cpp`)
Uses `TABLE_SIZE = 10` buckets (`Entry* buckets[10]`) with `id % TABLE_SIZE` and singly-linked collision chains. Stores non-owning `Node*` pointers into the Doubly Linked List and deletes only its own `Entry` nodes.

| Operation | Average | Worst Case | Notes |
| :--- | :---: | :---: | :--- |
| `insertTask(id, Node*)` | $O(1)$ | $O(n)$ | Rejects `id <= 0`, `nullptr`, and duplicate IDs. |
| `searchTask(id)` | $O(1)$ | $O(n)$ | Returns matching `Node*` or `nullptr`. |
| `deleteTask(id)` | $O(1)$ | $O(n)$ | Removes only the `Entry` node from the bucket chain. |

### 3. Binary Min-Heap (`backend/src/min_heap.cpp`)
Uses a fixed-size 0-based array `Task heap[HEAP_SIZE]` (`HEAP_SIZE = 1000`). **Only `Pending` tasks are inserted.**

**Scheduling Order:**
1. **Priority:** `High` → `Medium` → `Low`
2. **Deadline:** Earlier `YYYY-MM-DD` date first
3. **Tie-breaker:** Smaller task `id` first

| Operation | Time Complexity | Notes |
| :--- | :---: | :--- |
| `insertTask(task)` | $O(\log n)$ | Rejects invalid/`Completed` tasks; restores order via `heapifyUp`. |
| `getTop(task)` | $O(1)$ | Reads `heap[0]` without modifying the heap. |
| `extractMin(task)` | $O(\log n)$ | Removes `heap[0]` and restores order via `heapifyDown`. |
| `buildHeap(Node *head)` | $O(n \log n)$ | Rebuilds the heap from the DLL, excluding `Completed` tasks. |
| `copySorted(...)` / `displaySchedule()` | $O(n \log n)$ | Extracts from a temporary copy so the active heap stays intact. |

---

## Project Architecture

StudyFlow uses a single-translation-unit C++ architecture (no `.h`/`.hpp` files): `main.cpp` includes all modules in dependency order using `#ifndef` include guards, and `CMakeLists.txt` compiles `src/main.cpp` as the sole translation unit.

```mermaid
flowchart LR
    UI["Browser Frontend<br/>(HTML / CSS / JS)"] -->|HTTP JSON| Server["HttpServer<br/>(Winsock 127.0.0.1:8080)"]
    Server --> Manager["TaskManager"]
    Manager --> DLL["DoublyLinkedList<br/>(Owns Node*)"]
    Manager --> HT["HashTable<br/>(ID -> Node*)"]
    Manager --> Heap["MinHeap<br/>(Pending Schedule)"]
    Manager --> Store["FileStorage<br/>(data/tasks.txt)"]
```

---

## Project Structure

```text
StudyFlow/
├── .vscode/
│   └── settings.json
├── backend/
│   ├── build/                        # CMake / Ninja build output (ignored in Git)
│   ├── data/                         # Local runtime task storage (tasks.txt)
│   ├── src/
│   │   ├── interfaces.cpp            # Shared structs, constants, class declarations
│   │   ├── task.cpp                  # Task validation (ID, blank text, date/leap-year, priority, status)
│   │   ├── doubly_linked_list.cpp    # Custom Doubly Linked List
│   │   ├── hash_table.cpp            # Custom Hash Table (Separate Chaining)
│   │   ├── min_heap.cpp              # Custom Binary Min-Heap
│   │   ├── file_storage.cpp          # Pipe-delimited save/load persistence
│   │   ├── task_manager.cpp          # Coordinates DLL, HashTable, MinHeap, FileStorage
│   │   ├── http_server.cpp           # Local Winsock HTTP/1.1 + JSON API server
│   │   └── main.cpp                  # Entry point (automated test suite & --server mode)
│   └── CMakeLists.txt
├── frontend/
│   ├── css/
│   │   └── style.css                 # Responsive single-page dashboard styles
│   ├── js/
│   │   └── script.js                 # Vanilla JS fetch() client and DOM rendering
│   └── index.html                    # StudyFlow dashboard
├── .gitignore
└── README.md
```

---

## Prerequisites and Software Installation

Follow these steps in order on a fresh Windows 10/11 laptop.

### 1. Git for Windows
- **What it is:** Version control tool used to download (clone) the project from GitHub and track code changes.
- **Why StudyFlow needs it:** Needed to clone the repository and collaborate with teammates.
- **Download:** [https://git-scm.com/downloads/win](https://git-scm.com/downloads/win)
- **Install:** Run the installer, click **Next** through the default options, and finish.
- **Verify in PowerShell:**
  ```powershell
  git --version
  ```

### 2. Visual Studio Code (VS Code)
- **What it is:** Code editor for viewing, editing, and building the C++ and frontend files.
- **Why StudyFlow needs it:** Our workspace includes `.vscode/settings.json` configured for the C++ backend.
- **Download:** [https://code.visualstudio.com/](https://code.visualstudio.com/)
- **Install:**
  1. Run the installer (check **"Add to PATH"** if shown).
  2. Open VS Code, press `Ctrl+Shift+X`, and install:
     - **C/C++** (by Microsoft)
     - **CMake Tools** (by Microsoft)
- **Verify in PowerShell:**
  ```powershell
  code --version
  ```

### 3. MSYS2 (Provides GCC, CMake, and Ninja)
- **What it is:** A Windows software environment that provides native Linux-style developer tools and the **UCRT64** C++ toolchain.
- **Why StudyFlow needs it:** Provides the exact **GCC/G++ compiler**, **CMake**, and **Ninja** build tool used to compile StudyFlow.
- **Download:** [https://www.msys2.org/](https://www.msys2.org/)
- **Install:** Run the downloaded `.exe` installer and keep the default installation folder: **`C:\msys64`**.

### 4–6. GCC / G++, CMake, and Ninja (Installed via MSYS2 UCRT64)
Instead of installing separate Windows installers for GCC, CMake, and Ninja, install all three inside **MSYS2 UCRT64** (detailed in the next section) so their versions and libraries match cleanly.

### 7. Modern Web Browser
- **What it is:** Any up-to-date browser such as **Google Chrome**, **Microsoft Edge**, or **Mozilla Firefox**.
- **Why StudyFlow needs it:** Displays the StudyFlow HTML/CSS/JavaScript dashboard served at `http://127.0.0.1:8080`.

---

## MSYS2 UCRT64 Setup (Required Compiler Environment)

> **Important:** MSYS2 installs several terminal shortcuts (`MSYS2 MSYS`, `MSYS2 MINGW64`, `MSYS2 UCRT64`, etc.). You **must** use **`MSYS2 UCRT64`**.

### Step 1: Open and Identify the MSYS2 UCRT64 Terminal
1. Open the Windows Start Menu, search for **`MSYS2 UCRT64`**, and click it.
2. Confirm you are in the right terminal:
   - The prompt shows **`UCRT64`** (usually in purple/magenta).
   - Running `echo $MSYSTEM` prints **`UCRT64`**:
     ```bash
     # Run in MSYS2 UCRT64
     echo $MSYSTEM
     ```

### Step 2: Update MSYS2 Packages
Run the package updater inside **MSYS2 UCRT64**:
```bash
# Run in MSYS2 UCRT64
pacman -Syu
```
- Type `Y` when asked to proceed.
- If MSYS2 closes or asks you to restart the terminal to finish core updates, reopen **`MSYS2 UCRT64`** from the Start Menu and run:
  ```bash
  # Run in MSYS2 UCRT64
  pacman -Su
  ```

### Step 3: Install GCC, CMake, and Ninja for UCRT64
Run this command in **MSYS2 UCRT64** to install the exact packages:
```bash
# Run in MSYS2 UCRT64
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```
- `--needed` skips packages that are already up to date.
- Type `Y` when prompted to install.

### Step 4: Verify Tools Inside MSYS2 UCRT64
```bash
# Run in MSYS2 UCRT64
g++ --version
cmake --version
ninja --version
```
All three commands should print version information without errors.

### Step 5: Add UCRT64 to Windows `PATH` (So PowerShell & VS Code Can Use It)
1. Press the **Windows** key, type **`Edit environment variables for your account`**, and open it.
2. Under **User variables**, click **`Path`**, then click **Edit**.
3. Click **New** and add:
   ```text
   C:\msys64\ucrt64\bin
   ```
4. Click **OK** on all dialogs to save.
5. **Close and reopen** all PowerShell and VS Code windows so they load the updated `PATH`.

Verify in a **new PowerShell window**:
```powershell
# Run in PowerShell
g++ --version
cmake --version
ninja --version
```

### Step 6: Ensure VS Code Uses the Same UCRT64 Compiler
- When VS Code's CMake Tools extension asks to select a **Kit**, choose **`GCC ... (ucrt64)`** (`C:\msys64\ucrt64\bin\g++.exe`).
- Avoid selecting `MINGW64`, `MSVC`, or `Clang` kits if installed, so everyone on the team builds with the same UCRT64 toolchain.

---

## Clone, Build, and Run StudyFlow

Run the following commands in **PowerShell** (after adding `C:\msys64\ucrt64\bin` to `PATH`).

### 1. Clone the Repository and Open in VS Code
```powershell
# Run in PowerShell
git clone <your-repository-url>
cd StudyFlow
code .
```
*(Replace `<your-repository-url>` with your team's GitHub URL.)*

### 2. Enter the `backend` Folder
`CMakeLists.txt` is located inside `backend/`, and the server looks for `data/tasks.txt` and `../frontend/` relative to `backend/`. Always run build and run commands from **`backend/`**:

```powershell
# Run in PowerShell (from the StudyFlow root folder)
cd backend
```

### 3. Configure CMake with Ninja
```powershell
# Run in PowerShell (inside StudyFlow/backend)
cmake -G Ninja -B build
```
*Purpose:* Reads `CMakeLists.txt` and generates Ninja build files inside `backend/build/`.

### 4. Compile the Project
```powershell
# Run in PowerShell (inside StudyFlow/backend)
cmake --build build
```
*Purpose:* Compiles `src/main.cpp` (which includes all C++ modules) with C++17 and links Windows Winsock (`ws2_32`) to produce `backend/build/StudyFlow.exe`.

### 5. Run the Automated Test Suite
```powershell
# Run in PowerShell (inside StudyFlow/backend)
.\build\StudyFlow.exe
```
*Purpose:* Runs all 113 automated tests for Stages 2–5 and exits. The HTTP server does **not** start in this mode.

### 6. Start the HTTP Server
```powershell
# Run in PowerShell (inside StudyFlow/backend)
.\build\StudyFlow.exe --server
```
*Purpose:* Loads saved tasks from `backend/data/tasks.txt` and starts the local Winsock server on `127.0.0.1:8080`. Keep this terminal open while using the app.

### 7. Open the Dashboard in Your Browser
Open Chrome, Edge, or Firefox and go to:
```text
http://127.0.0.1:8080
```
To stop the server later, return to the PowerShell window and press **`Ctrl+C`**.

---

## Troubleshooting

| Problem | Cause | Solution |
| :--- | :--- | :--- |
| `'g++' is not recognized` / `'cmake' is not recognized` / `'ninja' is not recognized` | `C:\msys64\ucrt64\bin` is not in Windows `PATH`, or terminal was not restarted. | Install the 3 packages in **MSYS2 UCRT64**, add `C:\msys64\ucrt64\bin` to User `Path`, and **restart PowerShell/VS Code**. |
| Wrong MSYS2 terminal used | Opened `MSYS2 MSYS` or `MSYS2 MINGW64` instead of `MSYS2 UCRT64`. | Close it, open **`MSYS2 UCRT64`** from Start Menu, and verify `echo $MSYSTEM` prints `UCRT64`. |
| Winsock linking errors (`undefined reference to WSAStartup`, etc.) | Building manually with `g++` without `-lws2_32` instead of CMake. | Always build using `cmake -G Ninja -B build` and `cmake --build build` from `backend/`. `CMakeLists.txt` already links `ws2_32`. |
| `Failed to bind to 127.0.0.1:8080` | Another StudyFlow server window (or another app) is already using port `8080`. | Close the other terminal running `StudyFlow.exe --server` (press `Ctrl+C`) and start it again. |
| Dashboard shows `"Could not connect to StudyFlow server."` or blank data | Opened `frontend/index.html` directly as a `file://` URL, or server is not running. | Start `.\build\StudyFlow.exe --server` from `backend/` and open **`http://127.0.0.1:8080`** in the browser. |
| CMake / Ninja build directory errors after moving folders or switching compilers | Stale cache inside `backend/build/`. | Delete `backend/build` and reconfigure cleanly:<br>`Remove-Item -Recurse -Force build`<br>`cmake -G Ninja -B build`<br>`cmake --build build` |

---

## Important Notes for Teammates

- **No Node.js or Python required:** The frontend is pure HTML, CSS, and Vanilla JavaScript, and the C++ executable serves it directly.
- **No database installation required:** Tasks are saved locally in plain text at `backend/data/tasks.txt`.
- **C++17 single-translation-unit design:** Only `backend/src/main.cpp` is listed in `CMakeLists.txt`; it includes the other `.cpp` modules in dependency order. Do not add the other `.cpp` files directly to `add_executable(...)` in `CMakeLists.txt`, or you will get duplicate definition errors.
- **Working directory matters:** Always run `.\build\StudyFlow.exe --server` from **`StudyFlow/backend/`** so `data/tasks.txt` and `../frontend/` resolve correctly.

---

## How It Works

Lifecycle of creating a task:

1. **Browser UI (`script.js`)** – The user submits the Add Task form; JavaScript sends `POST /api/tasks` with a JSON payload.
2. **HTTP Server (`http_server.cpp`)** – Winsock reads the full request body using `Content-Length`, parses the JSON fields safely, and validates the task.
3. **TaskManager (`task_manager.cpp`)** – Checks `HashTable::searchTask()` to reject duplicate IDs, inserts the task into `DoublyLinkedList`, and stores `(id, Node*)` in `HashTable`.
4. **Heap Synchronization** – `TaskManager::syncHeap()` rebuilds `MinHeap` from the Doubly Linked List so `Pending` tasks remain ordered by urgency.
5. **Persistence (`file_storage.cpp`)** – `FileStorage::saveTasks()` writes the updated task list to `backend/data/tasks.txt`.
6. **Frontend Refresh** – The server returns `201 Created` JSON, and `script.js` refreshes `/api/stats`, `/api/tasks`, and `/api/schedule` on the dashboard.

---

## Testing

Running `.\build\StudyFlow.exe` (without `--server`) executes the built-in C++ test suite covering:

- **Stage 2 (33 checks):** Empty list behavior, insertions, hash collisions (Bucket 1), existing/missing/invalid ID searches, duplicate rejection, in-place updates, forward/backward traversal, deletion, and input/leap-year validation.
- **Stage 3 (24 checks):** Empty heap, single/multiple insertions, priority ordering, deadline ordering, ID tie-breaking, exclusion of `Completed` tasks, non-destructive `displaySchedule()`, `HEAP_SIZE` (1000) capacity limit, and `buildHeap()` from a DLL.
- **Stage 4 (17 checks):** Empty save/load, 6-field preservation (including commas, `|`, and `\`), missing file handling, corrupted record skipping, duplicate ID rejection on load, `Completed` task reload, and update persistence.
- **Stage 5 (39 checks):** `TaskManager` startup load, synchronized add/search/update/complete/delete operations, and persistence round-trip into a fresh `TaskManager`.

**Last verified test run:** `113 passed, 0 failed`. *(Tests were not re-executed during this documentation update.)*

---

## Team Contributions

| Member | Role / Modules | Responsibilities |
| :--- | :--- | :--- |
| `<Member 1 Name>` | `<Role / Module>` | `<Add verified contribution details>` |
| `<Member 2 Name>` | `<Role / Module>` | `<Add verified contribution details>` |
| `<Member 3 Name>` | `<Role / Module>` | `<Add verified contribution details>` |
| `<Member 4 Name>` | `<Role / Module>` | `<Add verified contribution details>` |

---

## Future Improvements

- Dynamic hash table resizing/rehashing when task counts grow beyond small demos.
- Filtering and sorting controls in the All Tasks table (by subject, priority, or status).
- Exporting study schedules to CSV or calendar (`.ics`) format.
- Automated HTTP API integration tests alongside the C++ unit/integration test suite.

---

## Fresh-Laptop Teammate Checklist

- [ ] Installed **Git for Windows** (`git --version` works in PowerShell)
- [ ] Installed **VS Code** with **C/C++** and **CMake Tools** extensions
- [ ] Installed **MSYS2** to `C:\msys64`
- [ ] Opened **MSYS2 UCRT64** (`echo $MSYSTEM` prints `UCRT64`) and ran `pacman -Syu`
- [ ] Installed `mingw-w64-ucrt-x86_64-gcc`, `mingw-w64-ucrt-x86_64-cmake`, and `mingw-w64-ucrt-x86_64-ninja`
- [ ] Added `C:\msys64\ucrt64\bin` to Windows User `Path` and restarted PowerShell / VS Code
- [ ] Verified `g++ --version`, `cmake --version`, and `ninja --version` in PowerShell
- [ ] Cloned repository and opened `StudyFlow` in VS Code
- [ ] Inside `StudyFlow\backend`, ran `cmake -G Ninja -B build` and `cmake --build build`
- [ ] Ran `.\build\StudyFlow.exe` and confirmed `113 passed, 0 failed`
- [ ] Ran `.\build\StudyFlow.exe --server` and opened `http://127.0.0.1:8080` in the browser

---

## License

No license is currently specified for this repository. Before publishing for public reuse or contributions, choose and add a `LICENSE` file (for example, the MIT License).
