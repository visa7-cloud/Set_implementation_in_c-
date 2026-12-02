# C++ & Qt Programming Project

**Author:** Marco Pietro Visauan  
**Student ID:** 914774  
**Email:** m.visauan@campus.unimib.it  

This repository contains both components of the C++ Programming project:
1. **Generic `set` Class:** A custom, dynamically allocated generic set container implemented in standard C++.
2. **Activity Manager:** A desktop GUI application built with Qt for personal task and schedule management.

---

## Part 1: Generic `set` Class (C++)

### Overview
The goal of this module is the implementation of a generic `set` container class in C++ that stores a collection of elements of type `T` while guaranteeing the absence of duplicates. The class is designed to manage memory dynamically without relying on standard library containers (such as `std::vector`), manually handling resource allocation and deallocation.

Genericity is achieved through two template parameters:
- **`T`**: The data type stored in the set.
- **`Equal`**: A functor defining the equality criterion between two elements (defaulted to `std::equal_to`).

### Design & Implementation Details

#### Memory Management
Elements are stored in a dynamically allocated array (`T* _data`), managed through a raw pointer and a `_size` member variable tracking the current number of stored items:
- **Insertion (`add`):** Each time a new element is added (if not already present), a new array of size `_size + 1` is allocated, existing elements are copied over, and the new element is appended.
- **Removal (`remove`):** Upon removing an element, the array is reallocated to size `_size - 1`.
- **Rationale:** While this approach incurs higher time complexity due to element copying on every modification, it guarantees optimal memory footprint with zero unused capacity.
- **Exception Safety in Constructors:** Constructors wrap allocation and copy operations inside `try-catch` blocks. If an exception occurs, `clear()` is invoked and the exception is rethrown to prevent memory leaks on partially constructed objects.

#### Iterators
Element traversal is provided through a `const_iterator` class. By design, **only constant iterators** are exposed: because a `set` relies on element uniqueness, allowing direct mutation through a non-const iterator (e.g., `*it = new_value`) could introduce duplicates and break the container's core invariant.

### Implemented Features

Beyond the core methods (`add`, `remove`, `contains`, `size`), the following functionality has been implemented:

#### Global Functions
Implemented as free functions rather than member methods to keep the class interface clean and minimal:
- **`operator+` (Union):** Implements set union, returning a new `set` containing all elements from the first operand along with all elements from the second.
- **`operator-` (Intersection):** Returns a new `set` containing exclusively the elements common to both sets.
- **`filter_out`:** Accepts a generic predicate `P` and returns a new `set` containing only the elements for which the predicate evaluates to `true`.

#### Custom Types & Persistence
To verify template genericity, a `struct Videogame` and its corresponding equality functors were defined in `main`. Since `Videogame` is a non-primitive type, stream insertion and extraction operators (`<<` and `>>`) were overloaded to support saving and loading sets to and from plain text files.

### Testing
- **Core Operations:** Verifies `add` (including duplicate rejection), `remove`, and `contains`.
- **Iterators:** Validates bidirectional traversal (`++` and `--`) and dereferencing.
- **Range Constructors:** Verifies constructing a `set` from a pair of iterators.
- **Global Operators:** Confirms that union (`+`), intersection (`-`), and `filter_out` work properly on sets of integers.
- **Custom Types & Persistence:** Uses `Videogame` to simulate a real-world dataset, testing non-primitive type support as well as `save` and `load` operations on text files.
- **Memory Stress Test:** Runs an insertion and removal loop of 1,000 elements to verify that repeated reallocations do not cause data corruption or memory leaks.

---

## Part 2: Activity Manager (Qt GUI)

### Overview
**Activity Manager** is a desktop GUI application built in C++ and Qt for personal daily task and schedule management. It allows users to create, edit, and organize tasks and events, filter their schedule by date through an interactive calendar, and automatically persist data to a local text file.

### Tech Stack & Environment

| Component | Specification |
| :--- | :--- |
| **Language** | C++ |
| **Framework** | Qt 6.10.1 |
| **Compiler** | MinGW 64-bit |

### Architecture & User Interface
The user interface (`MainWindow`) was designed using **Qt Designer** (`.ui` file) to maintain a clean separation between presentation and application logic. The layout is organized into two main logical sections:

- **Date Navigation:** A `QCalendarWidget` acts as the primary date filter. Selecting any day dynamically refreshes the schedule view to display only the items relevant to that date.
- **Schedule & Controls:**
  - A `QListWidget` displaying the filtered entries for the selected day.
  - An input panel composed of `QLineEdit`, `QComboBox`, and `QTimeEdit` widgets for creating and updating entries.
  - Action buttons to **Add**, **Edit**, and **Delete** items.

### Design & Implementation Details

#### Data Model
All scheduled items are represented using a single `struct Activity` and stored in memory within a `QList<Activity> activities` container. Because the distinction between a **Task** and an **Event** is purely behavioral (governing time-conflict rules) rather than structural, both share the exact same data fields.

#### Time Overlap Validation (`checkOverlap`)
Temporal conflict detection is enforced during insertion and editing through the `checkOverlap` method:
- **Tasks:** Cannot temporally overlap with other tasks.
- **Events:** Can freely overlap with both tasks and other events.

#### Recurrence Handling (`isActivityDateMatch`)
To prevent redundant records in memory, recurring items (Daily, Weekly, etc.) are stored only once. Visibility is computed dynamically at runtime: whenever the user selects a date on the calendar, `isActivityDateMatch` evaluates whether a stored recurring entry occurs on that day.

#### Data Persistence (`saveToFile`)
Application state is persisted in a plain text file (`attività_utente.txt`) stored in the executable's directory:
- **Automatic Saving:** `saveToFile` is triggered automatically after every state mutation (addition, modification, or deletion).
- **Storage Format:** Records are serialized using a pipe-delimited (`|`) plain text schema for straightforward readability and debugging:
  ```text
  Date|StartTime|EndTime|Type|Frequency|Title

  - **Parsing:** On startup, `QTextStream` reads the file line by line and splits each string to reconstruct the `Activity` objects in memory.

#### Chronological Sorting
To keep the schedule ordered by time, `operator<` is overloaded on `struct Activity`. Following every insertion or update, the list is sorted via `std::sort`.

### Key Features
- **Input Validation:** Prevents saving entries with an empty `Title` and enforces logical time boundaries (`StartTime < EndTime`).
- **Visual Differentiation:** List entries are color-coded for immediate readability (**Blue** for Events, **Dark Green** for Tasks).
- **UI Safeguards:** The **Edit** and **Delete** buttons remain disabled by default to prevent unintended actions, becoming active only when an entry is explicitly selected in the list.
