# 🐚 Mini Shell in C

A simple **Unix-like Mini Shell** built in C.  
It allows users to execute system commands, manage foreground/background processes, and handle job control with support for pipelines and signals.

---

## ✨ Features
- 💻 **Command Execution** – Run external system commands using `execvp()`
- ⚙️ **Built-in Commands** – Supports `cd`, `exit`, `jobs`, `fg`, `bg`
- 🔀 **Pipelines** – Execute multi-stage commands using pipes (`|`)
- ⏳ **Foreground & Background Execution** – Run processes using `&`
- 📋 **Job Control** – Manage jobs with `jobs`, `fg`, and `bg`
- 🔔 **Signal Handling**
  - `SIGINT` (Ctrl+C)
  - `SIGTSTP` (Ctrl+Z)
  - `SIGCHLD` (child process termination)
- 🔗 **Process Tracking** – Background and stopped jobs maintained using a linked list
- 🧩 **Modular Design** – Separate files for parsing, execution, signals, and job control

---

## 🛠️ Core Concepts Covered
- **Process Creation** → `fork()`
- **Program Execution** → `execvp()`
- **Process Synchronization** → `waitpid()`
- **Inter-Process Communication** → `pipe()`
- **Signal Handling** → `signal()`, `sigaction()`
- **Job Control**
- **Linked List Data Structures**

---

