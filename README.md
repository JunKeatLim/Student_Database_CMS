# 🎓 Class Management System Database (CMS Database)

A robust, C-based Command Line Interface (CLI) application designed to manage student records efficiently using advanced data structures.

---

## 📈 Project Overview

This system performs comprehensive management of student records, implementing custom algorithms for efficient data retrieval, statistical analysis, and interactive visualization. Built with modular, production-ready C code following software engineering best practices.

## 🚀 Features

* **Core CRUD Operations**: Insert, Query, Update, and Delete student records with validation
* **Fast Lookups**: Utilizes Hash Tables for O(1) student retrieval by ID
* **Advanced Analytics**: Calculate Mean, Median, Mode, Variance, and Standard Deviation
* **Visualizations**: Generates ASCII Histograms to visualize mark distributions
* **Data Persistence**: `OPEN` and `SAVE` commands to handle database files (`.txt`)
*  **Undo Capability**: Stack-based Undo functionality to revert accidental changes
* **Sorting**: View students sorted by ID, Name, or Mark in ascending/descending order
* **Access Control**: Role-based permissions differentiating between **Staff** (Write access) and **Student** (Read-only)

---

## 🏗️ Tech Stack

* **Language:** C 
* **Data Structures:** Hash Maps, Dynamic Arrays, Linked Lists
* **Testing:** Tcl / Expect Framework
* **Version Control:** Git/GitHub

---

## 📂 Project Structure

```text
.
├── commands/           → Command implementations (Insert, Query, Stats, etc.)
│   ├── insert_command.c
│   ├── query_command.c
│   └── ...
├── models/             → Data structures & Models
│   ├── student_table.c → Dynamic Array implementation
│   └── hash_table.c    → Hash Table implementation
├── tests/              → Automated testing scripts
│   └── run_full_cms_test.sh
├── utils.c             → Helper utility functions
├── main.c              → Entry point and REPL loop
├── constants.h         → Global constants and error codes
└── README.md           → Project documentation
````

-----

## ⚙️ Installation & Setup

### 1\. Clone the repository


### 2\. Prerequisites

Ensure you have the GCC compiler installed.

### 3\. Compile the project

```bash
gcc   -Wall -Wextra -g -I includes  -c src/cli_parser.c -o build/cli_parser.o
gcc   -Wall -Wextra -g -I includes   build/cli_parser.o  build/cli_tokenizer.o  build/commands/commands.o  build/commands/delete_command.o  build/commands/insert_command.o  build/commands/open_command.o  build/commands/query_command.o  build/commands/save_command.o  build/commands/show/show_all_command.o  build/commands/show/show_sort_command.o  build/commands/show/show_statistics_command.o  build/commands/show/show_summary_command.o  build/commands/undo_command.o  build/commands/update_command.o  build/constants.o  build/file_io.o  build/login.o  build/main.o  build/models/hash_table.o  build/models/student_table.o  build/utils.o  -o myapp 
```

### 4\. Run the application

```bash
./myapp.exe
```

-----

## 🧪 Validation & Testing

This project includes a comprehensive automated test suite written in **Tcl/Expect** to verify functionality and formatted output.

To validate the results:

  * Professors or developers can run the regression suite located in `/tests`.
  * Ensure `expect` is installed:
<!-- end list -->

```bash
sudo apt-get install expect  # On Ubuntu/Debian
```

  * Run the automated test script:
<!-- end list -->

```bash
cd tests
./test.sh
```

-----

## 📊 Example Output

**ASCII Histogram for Mark Distribution:**

```text
=== Mark Distribution ===
Range    | Graph                                | Count  (%)
---------|--------------------------------------|--------------
 0 - 9   |                                      | 0     (  0.0%)
10 - 19  |                                      | 0     (  0.0%)
20 - 29  | #######                              | 2     ( 25.0%)
30 - 39  |                                      | 0     (  0.0%)
40 - 49  |                                      | 0     (  0.0%)
50 - 59  |                                      | 0     (  0.0%)
60 - 69  | #######                              | 2     ( 25.0%)
70 - 79  | #######                              | 2     ( 25.0%)
80 - 89  |                                      | 0     (  0.0%)
90 - 100 | #######                              | 2     ( 25.0%)
```

-----

## 👨‍💻 Authors

  * **P5-1 Team** – Developers

-----

## 📚 References

  * [C Standard Library Documentation](https://en.cppreference.com/w/c/header)
  * [Tcl/Expect Documentation](https://core.tcl-lang.org/expect/index)

-----

## 📜 License

This project is for **academic purposes only**.