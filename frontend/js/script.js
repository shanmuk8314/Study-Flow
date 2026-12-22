// StudyFlow Frontend - Vanilla JavaScript

let editingTaskId = null;

// DOM Elements
const messageBox = document.getElementById("message-box");
const totalCountEl = document.getElementById("total-count");
const pendingCountEl = document.getElementById("pending-count");
const completedCountEl = document.getElementById("completed-count");

const formTitleEl = document.getElementById("form-title");
const taskForm = document.getElementById("task-form");
const taskIdInput = document.getElementById("task-id");
const taskNameInput = document.getElementById("task-name");
const taskSubjectInput = document.getElementById("task-subject");
const taskDeadlineInput = document.getElementById("task-deadline");
const taskPriorityInput = document.getElementById("task-priority");
const taskStatusInput = document.getElementById("task-status");
const statusGroup = document.getElementById("status-group");
const submitBtn = document.getElementById("submit-btn");
const cancelEditBtn = document.getElementById("cancel-edit-btn");

const searchForm = document.getElementById("search-form");
const searchIdInput = document.getElementById("search-id");
const clearSearchBtn = document.getElementById("clear-search-btn");
const refreshBtn = document.getElementById("refresh-btn");

const tasksBody = document.getElementById("tasks-body");
const scheduleList = document.getElementById("schedule-list");

function showMessage(text, isError) {
  messageBox.textContent = text;
  messageBox.classList.remove("hidden", "message-success", "message-error");
  if (isError) {
    messageBox.classList.add("message-error");
  } else {
    messageBox.classList.add("message-success");
  }
}

function createBadge(text, className) {
  const span = document.createElement("span");
  span.className = "badge " + className;
  span.textContent = text;
  return span;
}

function getPriorityBadgeClass(priority) {
  if (priority === "High") {
    return "badge-high";
  }
  if (priority === "Medium") {
    return "badge-medium";
  }
  return "badge-low";
}

function getStatusBadgeClass(status) {
  if (status === "Completed") {
    return "badge-completed";
  }
  return "badge-pending";
}

async function fetchStats() {
  const response = await fetch("/api/stats");
  const data = await response.json();
  if (!response.ok) {
    throw new Error(data.error || "Could not load summary stats.");
  }
  totalCountEl.textContent = data.total;
  pendingCountEl.textContent = data.pending;
  completedCountEl.textContent = data.completed;
}

async function fetchAllTasks() {
  const response = await fetch("/api/tasks");
  const data = await response.json();
  if (!response.ok) {
    throw new Error(data.error || "Could not load tasks.");
  }
  renderTasks(data.tasks || []);
}

async function fetchSchedule() {
  const response = await fetch("/api/schedule");
  const data = await response.json();
  if (!response.ok) {
    throw new Error(data.error || "Could not load priority schedule.");
  }
  renderSchedule(data.schedule || []);
}

async function refreshDashboard() {
  try {
    await fetchStats();
    await fetchAllTasks();
    await fetchSchedule();
  } catch (err) {
    showMessage(err.message || "Could not connect to StudyFlow server.", true);
  }
}

function renderTasks(tasks) {
  tasksBody.innerHTML = "";

  if (tasks.length === 0) {
    const row = document.createElement("tr");
    const cell = document.createElement("td");
    cell.colSpan = 7;
    cell.className = "empty-cell";
    cell.textContent = "No tasks found.";
    row.appendChild(cell);
    tasksBody.appendChild(row);
    return;
  }

  for (let i = 0; i < tasks.length; i++) {
    const task = tasks[i];
    const row = document.createElement("tr");

    const idCell = document.createElement("td");
    idCell.textContent = task.id;
    row.appendChild(idCell);

    const nameCell = document.createElement("td");
    nameCell.textContent = task.name;
    row.appendChild(nameCell);

    const subjectCell = document.createElement("td");
    subjectCell.textContent = task.subject;
    row.appendChild(subjectCell);

    const deadlineCell = document.createElement("td");
    deadlineCell.textContent = task.deadline;
    row.appendChild(deadlineCell);

    const priorityCell = document.createElement("td");
    priorityCell.appendChild(
      createBadge(task.priority, getPriorityBadgeClass(task.priority))
    );
    row.appendChild(priorityCell);

    const statusCell = document.createElement("td");
    statusCell.appendChild(
      createBadge(task.status, getStatusBadgeClass(task.status))
    );
    row.appendChild(statusCell);

    const actionsCell = document.createElement("td");
    actionsCell.className = "actions-cell";

    if (task.status !== "Completed") {
      const completeBtn = document.createElement("button");
      completeBtn.type = "button";
      completeBtn.className = "btn btn-success btn-small";
      completeBtn.textContent = "Complete";
      completeBtn.onclick = function () {
        completeTask(task.id);
      };
      actionsCell.appendChild(completeBtn);
    }

    const editBtn = document.createElement("button");
    editBtn.type = "button";
    editBtn.className = "btn btn-secondary btn-small";
    editBtn.textContent = "Edit";
    editBtn.onclick = function () {
      startEditTask(task);
    };
    actionsCell.appendChild(editBtn);

    const deleteBtn = document.createElement("button");
    deleteBtn.type = "button";
    deleteBtn.className = "btn btn-danger btn-small";
    deleteBtn.textContent = "Delete";
    deleteBtn.onclick = function () {
      deleteTask(task.id);
    };
    actionsCell.appendChild(deleteBtn);

    row.appendChild(actionsCell);
    tasksBody.appendChild(row);
  }
}

function renderSchedule(schedule) {
  scheduleList.innerHTML = "";

  if (schedule.length === 0) {
    const emptyMsg = document.createElement("p");
    emptyMsg.className = "empty-cell";
    emptyMsg.textContent = "No pending tasks to schedule.";
    scheduleList.appendChild(emptyMsg);
    return;
  }

  for (let i = 0; i < schedule.length; i++) {
    const task = schedule[i];
    const card = document.createElement("div");
    card.className = "schedule-item";

    const topRow = document.createElement("div");
    topRow.className = "schedule-top";

    const rankSpan = document.createElement("span");
    rankSpan.className = "schedule-rank";
    rankSpan.textContent = "#" + (i + 1) + " (ID " + task.id + ")";
    topRow.appendChild(rankSpan);

    topRow.appendChild(
      createBadge(task.priority, getPriorityBadgeClass(task.priority))
    );

    const titleEl = document.createElement("div");
    titleEl.className = "schedule-title";
    titleEl.textContent = task.name;

    const metaEl = document.createElement("div");
    metaEl.className = "schedule-meta";
    metaEl.textContent = task.subject + " • Due: " + task.deadline;

    card.appendChild(topRow);
    card.appendChild(titleEl);
    card.appendChild(metaEl);
    scheduleList.appendChild(card);
  }
}

function startEditTask(task) {
  editingTaskId = task.id;
  formTitleEl.textContent = "Edit Task (ID " + task.id + ")";
  submitBtn.textContent = "Save Changes";
  cancelEditBtn.classList.remove("hidden");
  statusGroup.classList.remove("hidden");

  taskIdInput.value = task.id;
  taskIdInput.disabled = true;
  taskNameInput.value = task.name;
  taskSubjectInput.value = task.subject;
  taskDeadlineInput.value = task.deadline;
  taskPriorityInput.value = task.priority;
  taskStatusInput.value = task.status;

  const formSection = document.getElementById("form-section");
  if (formSection) {
    formSection.scrollIntoView({ behavior: "smooth", block: "start" });
  }
}

function resetForm() {
  editingTaskId = null;
  formTitleEl.textContent = "Add New Task";
  submitBtn.textContent = "Add Task";
  cancelEditBtn.classList.add("hidden");
  statusGroup.classList.add("hidden");

  taskForm.reset();
  taskIdInput.disabled = false;
  taskPriorityInput.value = "Medium";
}

taskForm.addEventListener("submit", async function (event) {
  event.preventDefault();

  const idValue = parseInt(taskIdInput.value, 10);
  const nameValue = taskNameInput.value.trim();
  const subjectValue = taskSubjectInput.value.trim();
  const deadlineValue = taskDeadlineInput.value;
  const priorityValue = taskPriorityInput.value;
  const statusValue = taskStatusInput.value;

  try {
    if (editingTaskId === null) {
      const response = await fetch("/api/tasks", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({
          id: idValue,
          name: nameValue,
          subject: subjectValue,
          deadline: deadlineValue,
          priority: priorityValue
        })
      });
      const data = await response.json();
      if (!response.ok) {
        showMessage(data.error || "Failed to add task.", true);
        return;
      }
      showMessage(data.message || "Task added successfully.", false);
    } else {
      const response = await fetch("/api/tasks/" + editingTaskId, {
        method: "PUT",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({
          name: nameValue,
          subject: subjectValue,
          deadline: deadlineValue,
          priority: priorityValue,
          status: statusValue
        })
      });
      const data = await response.json();
      if (!response.ok) {
        showMessage(data.error || "Failed to update task.", true);
        return;
      }
      showMessage(data.message || "Task updated successfully.", false);
    }

    resetForm();
    await refreshDashboard();
  } catch (err) {
    showMessage("Could not connect to StudyFlow server.", true);
  }
});

cancelEditBtn.addEventListener("click", function () {
  resetForm();
});

async function completeTask(id) {
  try {
    const response = await fetch("/api/tasks/" + id + "/complete", {
      method: "PATCH"
    });
    const data = await response.json();
    if (!response.ok) {
      showMessage(data.error || "Failed to mark task as completed.", true);
      return;
    }
    showMessage(data.message || "Task marked as completed.", false);
    await refreshDashboard();
  } catch (err) {
    showMessage("Could not connect to StudyFlow server.", true);
  }
}

async function deleteTask(id) {
  try {
    const response = await fetch("/api/tasks/" + id, {
      method: "DELETE"
    });
    const data = await response.json();
    if (!response.ok) {
      showMessage(data.error || "Failed to delete task.", true);
      return;
    }
    if (editingTaskId === id) {
      resetForm();
    }
    showMessage(data.message || "Task deleted successfully.", false);
    await refreshDashboard();
  } catch (err) {
    showMessage("Could not connect to StudyFlow server.", true);
  }
}

searchForm.addEventListener("submit", async function (event) {
  event.preventDefault();
  const idText = searchIdInput.value.trim();
  if (idText === "") {
    await refreshDashboard();
    return;
  }

  try {
    const response = await fetch("/api/tasks/" + idText);
    const data = await response.json();
    if (!response.ok) {
      renderTasks([]);
      showMessage(data.error || "Task not found.", true);
      return;
    }
    renderTasks([data.task]);
    showMessage("Showing task ID " + data.task.id + ".", false);
  } catch (err) {
    showMessage("Could not connect to StudyFlow server.", true);
  }
});

clearSearchBtn.addEventListener("click", async function () {
  searchIdInput.value = "";
  messageBox.classList.add("hidden");
  await refreshDashboard();
});

refreshBtn.addEventListener("click", async function () {
  await refreshDashboard();
});

// Load dashboard data when page opens
refreshDashboard();
