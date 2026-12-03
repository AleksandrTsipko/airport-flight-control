# ✈️ Airport Flight Control

A console-based **airport flight scheduling system** written in modern C++. It manages a live board of departures and arrivals — adding, cancelling, rescheduling and delaying flights — while keeping every flight automatically ordered by time using a **custom-built, templated sorted linked list** (no STL containers).

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.15%2B-064F8C?logo=cmake&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022-5C2D91?logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

---

## 💡 The Idea

Airports need a single, always-sorted source of truth for their flight schedule. Every change — a new flight, a cancellation, a delay — must keep the board in chronological order so that controllers and passengers always see what's happening next.

This project models that problem from the ground up:

- **Flights are stored in a self-sorting data structure**, so the schedule is chronological at all times without ever calling a sort routine.
- **Delays are first-class data** — each flight keeps its original time *and* its expected time, with automatic hour/day rollover.
- **The board is filtered against the current time**, showing only flights that are still upcoming.
- **State persists between sessions** — the schedule is loaded from a file on start-up and a formatted departures/arrivals board is exported on exit.

## ✨ Features

| Feature | Description |
|---|---|
| ➕ Add flight | Register a new departure or arrival; it's inserted directly into its chronological position |
| ❌ Cancel flight | Remove a flight by its flight number |
| 🕒 Reschedule | Change a flight's time — the record is re-positioned in the schedule automatically |
| ⏳ Add delay | Attach a delay and compute the new expected time (handles minute → hour → day overflow) |
| 📋 Live boards | View all flights, or departures / arrivals still upcoming relative to the current time |
| 💾 File I/O | Load the schedule from `flights.txt`, export a formatted board to `AFC.txt` |

## 🛠️ Tech Stack & Concepts

**Language & tooling**
- **C++17** — standard library only (`<iostream>`, `<fstream>`, `<string>`)
- **CMake** — cross-platform build
- **MSVC / Visual Studio 2022** — primary development environment (GCC and Clang also supported)

**Engineering concepts demonstrated**
- **Generic programming** — `List<T>` and `Node<T>` class templates, reusable for any comparable type
- **Custom data structure design** — singly linked list with *sorted insertion*, search, removal and indexed access
- **Manual memory management** — explicit `new` / `delete`, `std::nothrow` allocation with error codes, and the **Rule of Three** (destructor, copy constructor, copy assignment) for safe deep copies
- **Operator overloading** — `operator<` orders flights by time, `operator==` identifies them by flight number, letting the generic list stay domain-agnostic
- **Encapsulation & separation of concerns** — the data structure (`List<T>`), the domain model (`FlightRec`, `TimeRec`) and the application logic (`Editor`) are cleanly layered
- **Error handling via enums** — `success`, `overflow`, `underflow`, `notFound`
- **File persistence** — parsing structured input and generating a formatted report

## 🏗️ Architecture

```mermaid
classDiagram
    class Editor {
        -List~FlightRec~ flights
        +addFlight()
        +deleteFlight()
        +editTime()
        +addDelay()
        +displayAll()
        +displayDepFlights(hour, min)
        +displayArrFlights(hour, min)
        +readFromFile()
        +loadToFile(hour, min)
    }
    class List~T~ {
        #Node~T~* head
        +insert(T) errorCode
        +remove(T) errorCode
        +getElement(index, T) errorCode
        +returnElement(T)
        +size() int
        +empty() bool
        +clear()
    }
    class Node~T~ {
        +T entry
        +Node~T~* next
    }
    class FlightRec {
        +string FlightNO
        +string Destination
        +TimeRec Time
        +FlightType Ftype
        +bool Delay
        +TimeRec ExpectedTime
    }
    class TimeRec {
        +int hour
        +int min
    }
    Editor --> List~T~ : uses
    List~T~ o-- Node~T~ : owns
    Node~T~ --> FlightRec : stores
    FlightRec *-- TimeRec
```

**How sorted insertion works:** when a flight is added (or its time changes), the list walks from the head and splices the new node in front of the first flight with a later time — an `O(n)` operation that keeps the whole schedule ordered without ever running a full sort.

## 📁 Project Structure

```
.
├── src/
│   └── AirportFlightControl.cpp   # Data structure, domain model & application logic
├── data/
│   └── flights.txt                # Sample flight schedule (input)
├── docs/
│   └── sample-output.txt          # Example exported departures/arrivals board
├── CMakeLists.txt
└── README.md
```

## 🚀 Getting Started

### Prerequisites
- A C++17 compiler (MSVC, GCC or Clang)
- CMake 3.15+

### Build & run

```bash
git clone https://github.com/AleksandrTsipko/airport-flight-control.git
cd airport-flight-control

cmake -S . -B build
cmake --build build --config Release
```

The build copies `data/flights.txt` next to the executable automatically. Run it from that folder:

```bash
# Linux / macOS
cd build && ./airport_flight_control

# Windows (Visual Studio generator)
cd build\Release && airport_flight_control.exe
```

> **Visual Studio users:** *File → Open → Folder…* and select the repository — VS 2022 detects `CMakeLists.txt` and configures the project automatically.

## 🖥️ Usage

```text
Welcome to Airport Flight Control
Please, enter current time
Hours :12
Minutes: 00

1)Enter a new flight
2)Cancel a flight
3)Modify time of a flight
4)Add delay to a flight
5)Display all flights
6)Display departure flights
7)Display arrival flights
8)Exit
```

### Input format (`data/flights.txt`)

One flight per line:

```text
<FlightNo> <Destination> <Hour> <Min> <Delayed 0|1> <ExpectedHour> <ExpectedMin> <Arrival|Departure>
```

```text
RO393 MILANO 16 34 1 17 34 Departure
CY345 SAINT-P 4 50 0 0 0 Arrival
```

### Exported board (`AFC.txt`)

On exit the program writes a formatted departures/arrivals board — see [`docs/sample-output.txt`](docs/sample-output.txt) for a full example.

## 🔭 Possible Improvements

- Replace the linear-time list with a balanced BST or `std::map` for `O(log n)` lookups on large schedules
- Represent time as minutes-since-midnight to simplify comparisons and delay arithmetic
- Add input validation and unit tests (e.g. GoogleTest / Catch2)
- Split the single source file into headers (`List.h`, `Flight.h`, `Editor.h`)
