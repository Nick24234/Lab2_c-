// === Task 1.2.1 ===
#include <iostream>
#include <thread>
#include <mutex>
#include <queue>
#include <atomic>
#include <chrono>
#include <locale>
#include <windows.h>

using namespace std;

mutex m;
queue<int> q;
atomic<bool> done{ false };

bool isPrime(int x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (int i = 3; i * 1LL * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

void DataPreparation() {
    cout << "Введіть числа (Ctrl+Z для завершення):\n";
    int val;
    while (cin >> val) {
        lock_guard<mutex> lk(m);
        q.push(val);
    }
    done.store(true);
}

void DataProcessing() {
    unique_lock<mutex> lk(m);
    while (!done.load()) {
        lk.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
        lk.lock();
    }
    while (!q.empty()) {
        int x = q.front(); q.pop();
        if (isPrime(x)) cout << "Просте: " << x << "\n";
    }
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "ukr");

    thread tPrep(DataPreparation);
    thread tProc(DataProcessing);

    tPrep.detach();
    tProc.join();
}

// === Task 1.2.2 ===
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <locale>
#include <windows.h>

using namespace std;

mutex m;
condition_variable cv;
int flag = 0;

void Waits(int id) {
    {
        lock_guard<mutex> lk(m);
        cout << "Потік " << id << " входить у стан очікування...\n";
    }
    unique_lock<mutex> lk(m);
    cv.wait(lk, [] { return flag == 1; });
    cout << "Потік " << id << " прокинувся!\n";
}

void Awake() {
    this_thread::sleep_for(chrono::milliseconds(100));
    cout << "Awake: перше повідомлення (notify_all)\n";
    cv.notify_all();

    this_thread::sleep_for(chrono::milliseconds(100));
    {
        lock_guard<mutex> lk(m);
        flag = 1;
        cout << "Awake: друге повідомлення (notify_all), flag=1\n";
    }
    cv.notify_all();
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "ukr");

    thread w1(Waits, 1), w2(Waits, 2), w3(Waits, 3);
    thread a(Awake);

    a.join();
    w1.join(); w2.join(); w3.join();
}


// === Task 1.2.3 ===
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <locale>
#include <windows.h>

using namespace std;

mutex m;
condition_variable cv;
int flag = 0;

void Worker(int id) {
    unique_lock<mutex> lk(m);
    cv.wait(lk, [] { return flag == 1; });
    cout << "Повідомлення з потоку " << id << "\n";
}

void Notifier() {
    this_thread::sleep_for(chrono::milliseconds(100));
    cout << "Notify: notify_one()\n";
    cv.notify_one();
    {
        lock_guard<mutex> lk(m);
        flag = 1;
    }
    cv.notify_all();
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "ukr");

    thread t1(Worker, 1), t2(Worker, 2), t3(Worker, 3);
    thread n(Notifier);

    n.join();
    t1.join(); t2.join(); t3.join();
}


// === Task 1.2.4 ===
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <locale>
#include <windows.h>

using namespace std;

mutex m;
condition_variable cv;
queue<int> q;
bool input_done = false;

bool isPrime(int x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (int i = 3; i * 1LL * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

void DataPreparation() {
    cout << "Введіть числа (Ctrl+Z для завершення):\n";
    int val;
    while (cin >> val) {
        {
            lock_guard<mutex> lk(m);
            q.push(val);
        }
        cv.notify_one();
    }
    {
        lock_guard<mutex> lk(m);
        input_done = true;
    }
    cv.notify_all();
}

void DataProcessing() {
    while (true) {
        unique_lock<mutex> lk(m);
        cv.wait(lk, [] { return !q.empty() || input_done; });
        while (!q.empty()) {
            int x = q.front(); q.pop();
            lk.unlock();
            if (isPrime(x)) cout << "Просте: " << x << "\n";
            lk.lock();
        }
        if (input_done && q.empty()) break;
    }
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "ukr");

    thread tPrep(DataPreparation);
    thread tProc(DataProcessing);

    tPrep.detach();
    tProc.join();
}


// === Task 1.2.5 ===
#include <iostream>
#include <future>
#include <chrono>
#include <cmath>
#include <locale>
#include <windows.h>

using namespace std;

bool isPrime(long long x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (long long i = 3; i * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

long long nthPrime(long long n) {
    long long count = 0, x = 1;
    while (count < n) {
        x++;
        if (isPrime(x)) count++;
    }
    return x;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "ukr");

    cout << "Введіть n: ";
    long long n; cin >> n;

    auto f_def = async(launch::deferred, nthPrime, n);
    auto f_async = async(launch::async, nthPrime, n);

    cout << "Введіть функцію (sqrt/sin/log): ";
    string fn; cin >> fn;
    if (fn == "sqrt") cout << "sqrt(n)=" << sqrt((double)n) << "\n";
    if (fn == "sin")  cout << "sin(n)=" << sin((double)n) << "\n";
    if (fn == "log")  cout << "log(n)=" << log((double)n) << "\n";

    auto t1 = chrono::steady_clock::now();
    auto res1 = f_def.get();
    auto t2 = chrono::steady_clock::now();

    auto t3 = chrono::steady_clock::now();
    auto res2 = f_async.get();
    auto t4 = chrono::steady_clock::now();

    cout << "Deferred: " << res1 << " час = "
        << chrono::duration_cast<chrono::milliseconds>(t2 - t1).count() << " ms\n";
    cout << "Async: " << res2 << " час = "
        << chrono::duration_cast<chrono::milliseconds>(t4 - t3).count() << " ms\n";
}


// === Task 1.2.6 ===
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <future>
#include <locale>
#include <windows.h>
#include <sstream>

using namespace std;

mutex m;
condition_variable cv;
deque<packaged_task<long long()>> tasks;
deque<long long> ns;
bool stop_input = false;

bool isPrime(long long x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (long long i = 3; i * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

long long nthPrime(long long n) {
    long long count = 0, x = 1;
    while (count < n) {
        x++;
        if (isPrime(x)) count++;
    }
    return x;
}

long long to_ll(const string& s) {
    stringstream ss(s);
    long long x;
    ss >> x;
    return x;
}

void Worker() {
    while (true) {
        packaged_task<long long()> task;
        long long nval;
        {
            unique_lock<mutex> lk(m);
            cv.wait(lk, [] { return !tasks.empty() || stop_input; });
            if (tasks.empty() && stop_input) break;
            task = move(tasks.front()); tasks.pop_front();
            nval = ns.front(); ns.pop_front();
        }
        future<long long> fut = task.get_future();
        task();
        cout << "n = " << nval << " → просте = " << fut.get() << "\n";
    }
    cout << "Потік Worker завершив роботу.\n";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "ukr");

    thread w(Worker);
    cout << "Вводьте n (натисніть q для завершення):\n";

    while (true) {
        string s;
        cin >> s;
        if (s == "q" || s == "Q") break;
        long long n = to_ll(s);

        packaged_task<long long()> t([n] { return nthPrime(n); });
        {
            lock_guard<mutex> lk(m);
            tasks.emplace_back(move(t));
            ns.emplace_back(n);
        }
        cv.notify_one();
    }

    {
        lock_guard<mutex> lk(m);
        stop_input = true;
    }
    cv.notify_all();
    w.join();
}


// === Task 1.2.7 ===
#include <iostream>
#include <thread>
#include <future>
#include <cmath>
#include <locale>
#include <windows.h>
#include <sstream>

using namespace std;

bool isPrime(long long x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (long long i = 3; i * i <= x; i += 2)
        if (x % i == 0) return false;
    return true;
}

long long nthPrime(long long n) {
    long long count = 0, x = 1;
    while (count < n) {
        x++;
        if (isPrime(x)) count++;
    }
    return x;
}

long long to_ll(const string& s) {
    stringstream ss(s);
    long long x;
    ss >> x;
    return x;
}

void Producer(long long n,
    promise<long long> promN,
    promise<bool> promSignal,
    promise<long long> promN10) {
    long long pN = nthPrime(n);
    promN.set_value(pN);

    promSignal.set_value(true);

    long long pN10 = nthPrime(n * 10);
    promN10.set_value(pN10);
}

void Consumer(long long n, future<bool> fSignal) {
    bool ok = fSignal.get();
    if (ok) {
        this_thread::sleep_for(chrono::seconds(2));
        cout << "sqrt(n) = " << sqrt((double)n) << "\n";
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "ukr");

    cout << "       n: ";
    string s;
    cin >> s;
    long long n = to_ll(s);

    promise<long long> promN;
    promise<bool> promSignal;
    promise<long long> promN10;

    future<long long> futN = promN.get_future();
    future<bool> futSig = promSignal.get_future();
    future<long long> futN10 = promN10.get_future();

    thread t1(Producer, n, move(promN), move(promSignal), move(promN10));
    thread t2(Consumer, n, move(futSig));

    cout << "n-         : " << futN.get() << "\n";
    cout << "(n*10)-         : " << futN10.get() << "\n";

    t1.join();
    t2.join();
}

