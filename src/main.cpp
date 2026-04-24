#include <bits/stdc++.h>
#include <chrono>
#include <thread>
#include <mutex>
#include <condition_variable>
using namespace std;

struct Order {
    int id;
    string type;   // BUY or SELL
    int price;
    int quantity;
    long long timestamp;
};

queue<Order> orderQueue;
mutex mtx;
condition_variable cv;
bool done = false;

// Order books
map<int, queue<Order>, greater<int>> buyOrders; // highest price first
map<int, queue<Order>> sellOrders;              // lowest price first

// Matching + Adding Order
void addOrder(Order order) {

    if (order.type == "BUY") {

        while (!sellOrders.empty() && order.quantity > 0) {

            auto bestSell = sellOrders.begin();

            if (bestSell->first > order.price) break;

            auto &q = bestSell->second;
            Order &sellOrder = q.front();

            int tradeQty = min(order.quantity, sellOrder.quantity);

            cout << "Trade Executed | Qty: " << tradeQty
                 << " | Price: " << bestSell->first << endl;

            order.quantity -= tradeQty;
            sellOrder.quantity -= tradeQty;

            if (sellOrder.quantity == 0) q.pop();
            if (q.empty()) sellOrders.erase(bestSell);
        }

        if (order.quantity > 0) {
            buyOrders[order.price].push(order);
        }

    } else { // SELL

        while (!buyOrders.empty() && order.quantity > 0) {

            auto bestBuy = buyOrders.begin();

            if (bestBuy->first < order.price) break;

            auto &q = bestBuy->second;
            Order &buyOrder = q.front();

            int tradeQty = min(order.quantity, buyOrder.quantity);

            cout << "Trade Executed | Qty: " << tradeQty
                 << " | Price: " << bestBuy->first << endl;

            order.quantity -= tradeQty;
            buyOrder.quantity -= tradeQty;

            if (buyOrder.quantity == 0) q.pop();
            if (q.empty()) buyOrders.erase(bestBuy);
        }

        if (order.quantity > 0) {
            sellOrders[order.price].push(order);
        }
    }
}

// Print Order Book
void printOrderBook() {
    cout << "\n===== ORDER BOOK =====\n";

    cout << "\nBUY SIDE (Highest → Lowest):\n";
    for (auto &p : buyOrders) {
        int totalQty = 0;
        queue<Order> temp = p.second;

        while (!temp.empty()) {
            totalQty += temp.front().quantity;
            temp.pop();
        }

        cout << "Price: " << p.first
             << " | Total Qty: " << totalQty << endl;
    }

    cout << "\nSELL SIDE (Lowest → Highest):\n";
    for (auto &p : sellOrders) {
        int totalQty = 0;
        queue<Order> temp = p.second;

        while (!temp.empty()) {
            totalQty += temp.front().quantity;
            temp.pop();
        }

        cout << "Price: " << p.first
             << " | Total Qty: " << totalQty << endl;
    }

    cout << "=======================\n";
}

void producer() {
    long long currentTime = 1;

    for (int i = 1; i <= 1000; i++) {
        Order o = {
            i,
            (i % 2 == 0 ? "BUY" : "SELL"),
            rand() % 50 + 90,
            rand() % 10 + 1,
            currentTime++
        };

        {
            lock_guard<mutex> lock(mtx);
            orderQueue.push(o);
        }

        cv.notify_one();
    }

    done = true;
    cv.notify_one();
}

void consumer() {
    while (true) {
        unique_lock<mutex> lock(mtx);

        cv.wait(lock, [] {
            return !orderQueue.empty() || done;
        });

        while (!orderQueue.empty()) {
            Order o = orderQueue.front();
            orderQueue.pop();

            lock.unlock();   // VERY IMPORTANT

            addOrder(o);     // your matching logic

            lock.lock();
        }

        if (done) break;
    }
}

int main() {
    cout << "Multithreaded Engine Started...\n";

    auto start = chrono::high_resolution_clock::now();

    thread t1(producer);
    thread t2(consumer);

    t1.join();
    t2.join();

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

    printOrderBook();

    cout << "\nExecution Time: " << duration.count() << " microseconds\n";

    return 0;
}