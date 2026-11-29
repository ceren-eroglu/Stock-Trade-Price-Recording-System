#include <new>
#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>
using namespace std;

class Vector {
private:
    double* data;
    int size, capacity;

    // Doubles the capacity when the array is full.
    bool Resize() {
        if (capacity > numeric_limits<int>::max() / 2) //Check if doubling causes overflow
            return false;
        int newCapacity = capacity * 2;
        double* newData = new (nothrow) double[newCapacity];
        if (newData == nullptr)
            return false;
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data; //Free old memory to prevent memory leaks
        data = newData; 
        capacity = newCapacity;
        return true;
    }  
public: 
    Vector() {
        size = 0;
        capacity = 4;
        data = new double[capacity];
    }

    ~Vector() {
        delete[] data;
    }
    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;

    // Adds a new trade price.
    void AddTrade(double price, int N) {
        if (!isfinite(price) || price <= 0) {
            cout << "Invalid price." << endl;
            return;
        }
        if (size == capacity && !Resize()) { //Resize if the array is full
            cout << "Memory allocation failed." << endl;
            return;
        }
        data[size] = price;
        size++;
        cout << "Trade added successfully." << endl;
        MovingAverage(N);
    }

    // Displays all recorded prices.
    void DisplayTradeHistory() {
        if (size == 0) {
            cout << "No trade records." << endl;
            return;
        }
        cout << "\nTrade History\nTrade No\tPrice\n";
        for (int i = 0; i < size; i++) {
            cout << i + 1 << "\t\t" << data[i] << endl;
        }
    }

    // Calculates the average of the last N trades.
    void MovingAverage(int N) {
        if (size < N) {
            cout << "Not enough trade records." << endl;
            return;
        }
        double sum = 0;
        for (int i = size - N; i < size; i++) { //Start from the last N trades
            sum += data[i];
        }
        cout << "\nLatest Moving Average\nTrade No\tPrice\t\tAverage\n";
        cout << size << "\t\t" << data[size - 1] << "\t\t" << sum / N << endl;
    }

    // Displays moving averages using a sliding window.
    void DisplayMovingAverageTable(int N) {
        if (size < N) {
            cout << "Not enough trade records." << endl;
            return;
        }
        double sum = 0;
        cout << "\nMoving Average Table (N = " << N << ")\n";
        cout << "Trade No\tPrice\t\tAverage\n";
        for (int i = 0; i < size; i++) {
            sum += data[i]; //Add the current price
            if (i >= N) {
                sum -= data[i - N]; //Remove the price outside the current window
            }
            cout << i + 1 << "\t\t" << data[i] << "\t\t";
            if (i >= N - 1) {
                cout << sum / N << endl;
            } else {
                cout << "N/A" << endl;
            }
        }
    }

    // Filters trades within the given price range.
    void FilterTrades(double minPrice, double maxPrice) {
        if (!isfinite(minPrice) || !isfinite(maxPrice) ||
            minPrice < 0 || minPrice > maxPrice) {
            cout << "Invalid price range." << endl;
            return;
        }
        if (size == 0) {
            cout << "No trade records." << endl;
            return;
        }
        bool found = false;
        cout << "\nFiltered Trades\nTrade No\tPrice\n";
        for (int i = 0; i < size; i++) {
            if (data[i] >= minPrice && data[i] <= maxPrice) {
                cout << i + 1 << "\t\t" << data[i] << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "No matching trades." << endl;
        }
    }

    // Reports the memory usage of the array.
    void MemoryUtilization() {
        cout << "\nMemory Capacity Report\n";
        cout << "Size: " << size << endl;
        cout << "Capacity: " << capacity << endl;
        cout << "Used memory: " << size * sizeof(double) << " bytes\n";
        cout << "Allocated memory: " << capacity * sizeof(double) << " bytes\n";
        cout << "Unused memory: " << (capacity - size) * sizeof(double) << " bytes\n";
        cout << "Memory utilization: " << 100.0 * size / capacity << "%\n";
    }
};

int main() {
    Vector trades;
    int choice, N;
    double price, minPrice, maxPrice;
    cout << fixed << setprecision(2);
    cout << "Stock Trade Price Recording System\n";
    cout << "Enter moving average window size (N): ";
    if (!(cin >> N) || N <= 0) {
        cout << "Invalid window size." << endl;
        return 0;
    }
    while (true) {
        cout << "\n========== MENU ==========\n";
        cout << "1. Add Trade Record\n2. Display Trade History\n";
        cout << "3. Moving Average Table\n4. Filter Trades by Price Range\n";
        cout << "5. Memory Capacity Report\n6. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input." << endl;
            continue;
        }
        if (choice == 1) {
            cout << "Enter trade price: ";
            if (cin >> price) {
                trades.AddTrade(price, N);
            }
        } else if (choice == 2) {
            trades.DisplayTradeHistory();
        } else if (choice == 3) {
            trades.DisplayMovingAverageTable(N);
        } else if (choice == 4) {
            cout << "Enter minimum price: ";
            if (cin >> minPrice) {
                cout << "Enter maximum price: ";
                if (cin >> maxPrice) {
                    trades.FilterTrades(minPrice, maxPrice);
                }
            }
        } else if (choice == 5) {
            trades.MemoryUtilization();
        } else if (choice == 6) {
            cout << "Program terminated." << endl;
            break;
        } else {
            cout << "Invalid menu choice." << endl;
        }
        if (cin.fail()) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input." << endl;
        }
    }
    return 0;
}
