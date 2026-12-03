## 1. String & Type Conversions

**Golden Rule:** Single digit (`0`–`9`) uses `'0'` math. Multi-digit numbers or full strings use `stoi` / `stoll` / `to_string`.

```cpp
// 1. char <-> int (ONLY for single digits '0' to '9')
char c = '7';
int digit = c - '0';       // 7 (char -> int)
char back = digit + '0';   // '7' (int -> char)

// 2. string <-> numbers (multi-digit)
string s = "12345";
int a = stoi(s);           // string -> int
long long b = stoll(s);    // string -> long long (use for large numbers!)
double d = stod("3.14");   // string -> double (handles decimals)
string str = to_string(a); // int/long long -> string

// 3. Common string operations
string text = "coding_exam";
string sub = text.substr(0, 6);        // "coding" -> substr(start_index, length)
size_t pos = text.find("exam");        // 7 (returns string::npos if not found)
if (text.find("xyz") == string::npos) { /* not found */ }

```

---

## 2. Input Handling (`cin`, `getline`, `stringstream`)

**Golden Rule:** Whenever you switch from `cin >> x` to `getline()`, `cin >>` leaves a leftover `\n` newline in the buffer. Always clear it with `cin >> ws` before `getline()`.

```cpp
// CASE A: Number followed by a full line with spaces
int n;
cin >> n;
cin >> ws;             // Eats all leftover newlines/spaces (safer than cin.ignore())
string line;
getline(cin, line);    // Reads the full line including spaces

// CASE B: Read unknown number of lines until EOF
string row;
while (getline(cin, row)) {
    if (row.empty()) continue;
    // process row
}

// CASE C: Split a line by SPACES using stringstream
string sentence = "10 20 30 40";
stringstream ss(sentence);
int num;
while (ss >> num) {    // Automatically skips spaces and parses into int/string
    // num is 10, then 20, then 30, then 40
}

// CASE D: Split a line by a CUSTOM DELIMITER (e.g., comma)
string csv = "apple,banana,cherry";
stringstream ss2(csv);
string token;
while (getline(ss2, token, ',')) {
    // token is "apple", then "banana", then "cherry"
}

```

---

## 3. Ordered vs. Unordered Maps & Sets

**Golden Rule:** Ordered containers (`map`, `set`) sort keys using less-than comparison. Unordered containers (`unordered_map`, `unordered_set`) need a hash function.

| Container | Lookup / Insert | Built-in Supported Keys | Needs Custom Logic For |
| --- | --- | --- | --- |
| `set` / `map` | $O(\log N)$ | `int`, `string`, `pair`, `vector`, pointers (`ListNode*`) | Custom structs or custom sort order |
| `unordered_set` / `unordered_map` | $O(1)$ avg | `int`, `long long`, `string`, pointers (`ListNode*`) | `pair`, `vector`, or custom structs (no built-in hash!) |

### Copy-Paste Custom Hash (For `pair` or `vector` in `unordered_map`)

If you ever want `pair` or `vector` as a key in an `unordered_map` or `unordered_set`, paste this struct above `main()`:

```cpp
struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        // Combines the two ints into one 64-bit value and hashes it
        return hash<long long>()(((long long)p.first << 32) ^ (unsigned int)p.second);
    }
};

// Usage:
unordered_map<pair<int, int>, int, PairHash> gridCount;
unordered_set<pair<int, int>, PairHash> visited;

```

*(Exam shortcut: If you don't want to write `PairHash` under time pressure and $O(\log N)$ is fast enough, just use a regular `map` or `set`—`pair` and `vector` work out of the box!)*

---

## 4. Iterators (`*` vs `->first` / `->second`) & `multiset`

**Golden Rule:** Functions like `.begin()`, `.rbegin()`, `.find()`, `max_element()`, and `min_element()` do **not** return values—they return **iterators** (which act like pointers).

* Points to **one value** (`set`, `multiset`, `vector`) $\rightarrow$ dereference with `*it`.
* Points to a **key-value pair** (`map`) $\rightarrow$ access fields with `it->first` and `it->second`.

```cpp
// 1. Vectors (max_element / min_element return iterators)
vector<int> v = {4, 1, 9, 2};
int mx = *max_element(v.begin(), v.end()); // 9
int mn = *min_element(v.begin(), v.end()); // 1

// 2. Ordered Set (iterators point to a single value -> use *)
set<int> st = {10, 20, 30};
int smallest = *st.begin();   // 10 (first element)
int largest  = *st.rbegin();  // 30 (last element)

// Deleting first and last element in set/map:
st.erase(st.begin());         // Deletes 10
st.erase(prev(st.end()));     // Deletes 30 (erase() NEVER accepts rbegin(), must use prev(end()))

// 3. Ordered Map (iterators point to pair<Key, Value> -> use ->)
map<int, string> mp = {{1, "one"}, {5, "five"}};
int minKey    = mp.begin()->first;    // 1
string minVal = mp.begin()->second;   // "one"
int maxKey    = mp.rbegin()->first;   // 5

// 4. Multiset (allows duplicates)
multiset<int> mst = {5, 5, 5, 10};
auto it = mst.find(5);                // Finds iterator to ONE 5
if (it != mst.end()) mst.erase(it);   // Deletes ONLY ONE 5 -> {5, 5, 10}
mst.erase(5);                         // Deletes ALL 5s -> {10}

```

---

## 5. Custom Comparators (One Struct for Everything)

**Golden Rule:** Always write a `struct Compare` with `a` and `b`. Think of `return true` as **"put `a` closer to the front than `b`."**

* For `sort`, `set`, and `map`, the **front** is index `0` (smallest).
* For `priority_queue`, C++ stores the top element at the **back** of its internal array—so the rule is **flipped** (largest ends up on top).

```cpp
struct Compare {
    bool operator()(const int& a, const int& b) const {
        return a < b; // <-- ONLY line you ever change! (NEVER use <= or >=)
    }
};

```

| Data Structure | Exact Syntax | Behavior when `return a < b;` |
| --- | --- | --- |
| **`sort` (vector)** | `sort(v.begin(), v.end(), Compare());` *(with `()`)* | **Ascending** (Smallest first) |
| **`set`** | `set<int, Compare> st;` *(no `()`)* | **Ascending** (Smallest first) |
| **`map`** | `map<int, int, Compare> mp;` *(no `()`)* | **Ascending** by key (Smallest first) |
| **`priority_queue`** | `priority_queue<int, vector<int>, Compare> pq;` *(no `()`)* | **Max-Heap** (Largest on top — **REVERSED!**) |

### Why Min-Heap `priority_queue` Looks So Ugly

A `priority_queue` template has 3 slots: `<DataType, UnderlyingContainer, Comparator>`. Because C++ doesn't let you skip the middle slot to reach the 3rd slot, you are forced to write `vector<T>` in the middle:

```cpp
// Min-Heap of pairs (smallest pair on top):
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minPQ;

// Same thing using your custom Compare struct (just flip < to >):
struct MinCompare {
    bool operator()(const pair<int, int>& a, const pair<int, int>& b) const {
        return a.first > b.first; // Reversed for priority_queue -> smallest first on top!
    }
};
priority_queue<pair<int, int>, vector<pair<int, int>>, MinCompare> customMinPQ;

```

---

## 6. Binary Search (`lower_bound` & `upper_bound`)

**Golden Rule:**

* `lower_bound` = first element **greater than or equal to** `x` (`>= x`).
* `upper_bound` = first element **strictly greater than** `x` (`> x`).

```cpp
vector<int> v = {10, 20, 20, 30, 40}; // MUST be sorted!

// 1. First element >= 20 (index 1)
int idx1 = lower_bound(v.begin(), v.end(), 20) - v.begin();

// 2. First element > 20 (index 3, which is value 30)
int idx2 = upper_bound(v.begin(), v.end(), 20) - v.begin();

// 3. Count how many times 20 appears in O(log N)
int freq = idx2 - idx1; // 3 - 1 = 2

// 4. Safe check before accessing v[idx1]
if (idx1 < (int)v.size()) {
    int val = v[idx1];
}

// EXAM TRAP: On a set/map, NEVER call std::lower_bound(st.begin(), st.end(), x) (runs in O(N)!).
// Always use the built-in member function (runs in O(log N)):
set<int> st = {10, 20, 30};
auto it = st.lower_bound(20);

```

---

## 7. Exam Boilerplate, GCD & Fermat's Little Theorem

**Golden Rule:** Under modulo `MOD = 1e9 + 7`, addition, subtraction, and multiplication work normally—**division does not**. To compute `(a / b) % MOD`, multiply `a` by `b^(MOD - 2) % MOD`.

```cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr int MOD = 1e9 + 7;

// Fast binary exponentiation: computes (base^exp) % MOD in O(log exp)
ll modPow(ll base, ll exp) {
    ll res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

// Modular division: computes (a / b) % MOD
ll modDiv(ll a, ll b) {
    return ((a % MOD) * modPow(b, MOD - 2)) % MOD;
}

void mathExamples() {
    int g = __gcd(12, 18);     // 6 (or std::gcd(12, 18) in C++17+)
    ll lcm = (12LL / g) * 18;  // Divide BEFORE multiplying to prevent overflow!

    // Safe modular subtraction (prevents negative results in C++)
    ll a = 3, b = 10;
    ll sub = (a - b + MOD) % MOD;
}

```