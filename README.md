# Deadlock Detection & Recovery Simulator  
### Banker’s Algorithm + Resource Allocation Graph (RAG)

---

## 📌 Overview

This project is a **Deadlock Detection and Recovery Simulator** built in **C++**.  
It uses:

- **Banker’s Algorithm** for safe state checking  
- **Resource Allocation Graph (RAG)** for deadlock cycle detection  
- **Manual & Automatic Deadlock Recovery**
- **External input file (`input.txt`)** for all initial data  
- **Logging (`simlog.txt`)**

The simulator is fully interactive and works using command-line commands.

---

## 🚀 Features

- ✔ Deadlock detection using RAG cycle detection  
- ✔ Manual recovery (user selects processes to terminate)  
- ✔ Automatic recovery (kills all processes in cycle)  
- ✔ Banker’s Algorithm for safe/unsafe allocation  
- ✔ Resource request + release  
- ✔ External input file (no code modification needed)  
- ✔ RAG visualization (text-based)  
- ✔ Command-based interface  
- ✔ Logging of all actions  

---

## 📁 Input File Format (`input.txt`)

```
P R
Max(P0)    Alloc(P0)
Max(P1)    Alloc(P1)
...
Max(Pn)    Alloc(Pn)
Available vector
```

### Example:

```
5 3
7 5 3   0 1 0
3 2 2   2 0 0
9 0 2   3 0 2
2 2 2   2 1 1
4 3 3   0 0 2
3 3 2
```

---

## 🧠 How It Works

### 🔹 Deadlock Detection  
A cycle in the RAG = **Deadlock**.

### 🔹 Recovery  
**Manual:** choose victim processes to kill.  
**Automatic:** system terminates all processes in the cycle.

### 🔹 Banker Algorithm  
Used to check if a state is safe before granting a request.

---

## 🛠 Commands

| Command | Description |
|--------|-------------|
| `show` | Display system state + RAG + deadlock status |
| `req pid a b c` | Process requests resources |
| `rel pid a b c` | Process releases resources |
| `dead` | Only checks if deadlock exists |
| `recover` | Start recovery (manual or auto) |
| `exit` | Quit simulator |

---

## ▶️ Sample Usage

```
> show
> req 1 1 0 2
> rel 3 0 1 0
> dead
> recover
> exit
```

---

## 🧪 Sample Output (Short Example)

```
--- Banker State ---
Available: 3 3 2

P#  Max       Alloc     Need
P0  7 5 3     0 1 0     7 4 3
P1  3 2 2     2 0 0     1 2 2
...

Deadlock status: NO DEADLOCK
```

---

## 🏃‍♂️ How to Run

### 1️⃣ Compile
```
g++ -std=c++17 main.cpp -o simulator
```

### 2️⃣ Run
```
./simulator
```

Make sure **input.txt** is in the same folder.

---

## 📂 Project Structure

```
├── main.cpp
├── input.txt
├── simlog.txt (auto-generated)
└── README.md
```

---

## 📌 Technologies Used

- C++ (OOP + STL)  
- Graph Algorithms  
- Cycle Detection  
- Banker’s Algorithm  
- File Handling  

---

## 👩🏻‍💻 Author

**Mansi Patel**  
Deadlock Detection & Recovery Simulator Project

---

## ⭐ If you like this project  
Please give it a **star ⭐ on GitHub!**

