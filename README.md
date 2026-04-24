# 🚀 Multithreaded Order Matching Engine (C++)

## 📌 Overview

This project implements a **high-performance multithreaded order matching engine** in C++, simulating how real-world stock exchanges like NASDAQ process buy and sell orders.

It demonstrates core concepts used in **low-latency trading systems**, including concurrency, efficient data structures, and price-time priority matching.

---

## ⚙️ Features

* ✅ Price-Time Priority Matching
* ✅ Partial Order Execution
* ✅ Multithreaded Architecture (Producer-Consumer Model)
* ✅ Thread Synchronization using Mutex & Condition Variables
* ✅ Efficient STL-based Order Book (map + queue)
* ✅ Simulation of 1000+ Orders
* ✅ Microsecond-Level Latency Measurement

---

## 🧠 System Design

### 🔹 Architecture

```
Producer Thread → Order Queue → Consumer Thread → Matching Engine → Order Book
```

### 🔹 Key Concepts

* **Order Book**: Maintains buy/sell orders sorted by price
* **Matching Engine**: Matches orders based on price-time priority
* **Concurrency Model**: Producer-consumer using mutex + condition_variable

---

## 🛠️ Tech Stack

* Language: C++17
* Libraries: STL (map, queue, thread, mutex, condition_variable)
* Compiler: g++ (MinGW)

---

## ▶️ How to Run

```bash
g++ src/main.cpp -o engine -pthread
./engine
```

---

## 📊 Sample Output

```
Trade Executed | Qty: 5 | Price: 100
Trade Executed | Qty: 5 | Price: 100

===== ORDER BOOK =====
BUY SIDE:
Price: 105 | Total Qty: 7

SELL SIDE:
Price: 100 | Total Qty: 5
```

---

## 🚀 Performance

* Processes **1000+ simulated orders**
* Achieves execution in **microseconds range**
* Designed with scalability in mind

---

## 📈 Future Improvements

* 🔹 Lock-free data structures (advanced concurrency)
* 🔹 Network-based order input (TCP/UDP)
* 🔹 Persistent storage (database integration)
* 🔹 Latency optimization & benchmarking

---

## 💡 Learnings

* Implemented real-world **matching engine logic**
* Understood **thread synchronization & concurrency**
* Explored **performance optimization in C++ systems**

---

## 🎯 Use Case

This project is relevant for:

* High-Frequency Trading (HFT) Systems
* Financial Technology (FinTech) Platforms
* Low-Latency Backend Systems

---

## 👨‍💻 Author

Shubham Gour
