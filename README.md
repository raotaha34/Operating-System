Mini Operating System Simulator | C | Fedora Linux | GCC

Project Overview:
The Mini Operating System (Mini OS) Simulator is an educational and technical project developed to simulate the fundamental operations of a real-world operating system. Built entirely in C and tested on Fedora Linux using GCC, this project replicates essential OS functionalities such as user authentication, memory management (paging), file system operations, and disk scheduling (SSTF algorithm) in a simplified, interactive environment.

The simulator provides a role-based interface, allowing users to log in as an Admin, Student, or Guest, each with different access privileges—mirroring the concept of Role-Based Access Control (RBAC) used in modern systems.

🎯 Purpose & Objectives

The goal of the Mini OS Simulator is to offer a hands-on understanding of operating system concepts through interactive simulation. It bridges the gap between theoretical OS learning and practical implementation, allowing users to:

Understand how an OS manages files, memory, and disk operations.

Learn about paging mechanisms, cache efficiency, and page fault handling.

Explore disk scheduling using the Shortest Seek Time First (SSTF) algorithm.

Experience real-world security handling through user authentication and logging mechanisms.

🧩 System Modules & Architecture

The project is modularly designed, following real OS structure and separation of concerns. Each module is implemented as
independent .c and .h files for scalability and clarity.

Module	Description
Authentication Module	Handles login, credential validation, and role-based access.
File System Module	Supports file creation, reading, writing, deletion, and listing.
Memory Manager Module	Simulates paging, tracks page faults, hit ratio, and LRU replacement.
Disk Scheduler Module	Implements SSTF algorithm for disk I/O request optimization.
Security Logger Module	Maintains a log file (security_log.txt) to track all login attempts and actions.
⚙️ Key Features

Role-Based Access Control (RBAC):

Admin: Full access (Memory, Disk, Security, Files).

Student: Limited file operations.

Guest: Read-only access.

Memory Management (Paging):

Simulates memory frames and page replacement using LRU (Least Recently Used) policy.

Tracks page faults, hit rate, and usage statistics.

Disk Scheduling (SSTF):

Optimizes disk head movement to minimize seek time.

Displays request order, total head movement, and performance metrics.

File System Simulation:

Custom file creation, reading, writing, and deletion with permission control.

Maintains a directory-like structure in memory.

Security & Logging:

Tracks failed login attempts, unauthorized actions, and session activities.

Logs stored persistently for system auditing.

🛠️ Technical Stack

Language: C

Operating System: Fedora Linux

Compiler: GCC (GNU Compiler Collection)

Libraries Used:

stdio.h, stdlib.h, string.h

Custom headers: security_module.h, file_system.h, memory_manager.h, disk_scheduler.h

🧠 Learning Outcomes

Gained deep insight into low-level system programming and modular OS design.

Applied core OS concepts — memory management, disk scheduling, access control, and file handling.

Strengthened understanding of C programming, data structures, and algorithm optimization.

Practiced software modularization, code abstraction, and debugging in Linux environments.

🚀 Future Enhancements

Introduce multithreading to simulate concurrent user sessions.

Add process scheduling algorithms (Round Robin, FCFS).

Integrate with databases for dynamic credential management.

Build a graphical interface using ncurses or GTK.

Enhance file encryption and user directories for realism.

📂 Project Outcome

The Mini OS Simulator successfully demonstrates how the core building blocks of an operating system work together cohesively.
It provides an interactive, modular, and educational platform that helps learners visualize how OS components — from login 
authentication to memory paging — operate at the system level.

🔗 Key Takeaway

“Building this Mini OS in C was more than just a coding exercise — it was an exploration into how complex systems operate
under the hood. This project deepened my appreciation for system design, performance optimization, and security in operating 
systems.”
