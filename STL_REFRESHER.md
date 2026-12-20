# STL Refresher for Competitive Programming (C++)

> Quick-reference notes for getting back into CP after a break.
> Local toolchain note: Apple Clang (`g++` on macOS) has **no** `<bits/stdc++.h>` and no PBDS.
> Either use explicit standard headers (as in `template.cpp`) or compile with `g++-14`.
> `run_cpp.sh` is set to `-O2 -std=c++17 -Wall -Wextra`.

---

## 1. Fast I/O & boilerplate

```cpp
ios::sync_with_stdio(false);
cin.tie(nullptr);
```

- Avoid `endl` (flushes every time); use `'\n'`.
- Use `long long` for anything that can exceed ~2e9; write `1LL * a * b`.
- Don't mix `scanf`/`printf` with `cin`/`cout` after disabling sync.

---

## 2. Containers — what to reach for

| Container | Use | Key operations | Complexity |
|---|---|---|---|
| `vector<T>` | default array | `push_back`, `pop_back`, `resize`, `reserve`, `assign`, `[]` | random O(1), `push_back` amortized O(1) |
| `array<T,N>` | small fixed array | `a[i]`, `a.size()` | stack, no heap |
| `pair<A,B>` | 2-tuple | `.first`, `.second`, `make_pair`, lexicographic compare | — |
| `tuple<...>` | multi-tuple | `make_tuple`, `get<i>`, `tie`, structured bindings | — |
| `set<T>` / `multiset<T>` | sorted unique / duplicates | `insert`, `erase`, `find`, `count`, `lower_bound`, `upper_bound` | O(log n) |
| `map<K,V>` / `multimap` | sorted key→value | `[]`, `at`, `find`, `count`, `insert`, `erase` | O(log n) |
| `unordered_set/map` | hash, avg O(1) | same as above | avg O(1), worst O(n) |
| `stack<T>`, `queue<T>` | DFS / BFS | `push`, `pop`, `top`/`front`, `size`, `empty` | O(1) |
| `deque<T>` | 0-1 BFS, sliding window | `push_front/back`, `pop_front/back`, `[]` | O(1) |
| `priority_queue<T>` | heap | `push`, `pop`, `top`, `empty` | O(log n) |
| `bitset<N>` | fixed bitmask | `set`, `reset`, `flip`, `count`, `[]`, `& \| ^` | O(N/64) |

### Snippets you'll use daily

```cpp
// 2D vector
vector<vector<int>> g(n, vector<int>(m, 0));
vector<vector<int>> adj(n);           // graph
for (auto &v : adj) v.reserve(n);     // avoid reallocations

// pair / tuple / structured bindings
pair<int,int> p = {3, 4};
sort(v.begin(), v.end(), [](auto &a, auto &b){
    if (a.first != b.first) return a.first < b.first;
    return a.second < b.second;
});
auto [a, b] = p;
for (auto &[key, val] : mp) { /* key is const */ }

// map access
auto it = mp.find(k);
if (it != mp.end()) use(it->second);
// mp[k] INSERTS default value if missing!
long long &ref = mp[k];               // careful

// set/multiset
s.erase(s.find(x));                   // multiset: erase ONE occurrence
ms.erase(x);                          // multiset: erases ALL occurrences
auto it2 = s.lower_bound(x);          // first >= x, member version is O(log n)
// don't call std::lower_bound on set — it's O(n) for bidirectional iterators

// priority queues
priority_queue<int> maxpq;                                             // max-heap
priority_queue<int, vector<int>, greater<int>> minpq;                  // min-heap
using P = pair<long long,int>;
priority_queue<P, vector<P>, greater<P>> pq;                           // Dijkstra

// custom: comparator returns true if a has LOWER priority than b
struct Cmp { bool operator()(const Node&a, const Node&b) const { return a.d > b.d; } };
priority_queue<Node, vector<Node>, Cmp> minHeapByD;                     // top = smallest d

// custom hash for unordered containers (prevents worst-case hacks)
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
unordered_map<long long, int, custom_hash> safe_mp;
// before inserting many keys: safe_mp.reserve(n); safe_mp.max_load_factor(0.7);
```

---

## 3. Algorithms cheat sheet

### Search / sort

```cpp
sort(v.begin(), v.end());
sort(v.rbegin(), v.rend());                              // descending
sort(v.begin(), v.end(), greater<pair<int,int>>());
stable_sort(...);

lower_bound(v.begin(), v.end(), x);   // first >= x
upper_bound(v.begin(), v.end(), x);   // first > x
binary_search(v.begin(), v.end(), x); // bool
equal_range(v.begin(), v.end(), x);   // pair<it,it>
nth_element(v.begin(), v.begin()+k, v.end()); // k-th element (0-based) avg O(n)
```

### Vector as set

```cpp
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());
```

### Permutations

```cpp
sort(v.begin(), v.end());
do { /* process */ } while (next_permutation(v.begin(), v.end()));
```

### Min/max / checks

```cpp
*min_element(v.begin(), v.end());
*max_element(v.begin(), v.end());
auto [mn, mx] = minmax_element(v.begin(), v.end());
int c = count(v.begin(), v.end(), x);
count_if(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
any_of / all_of / none_of
find(v.begin(), v.end(), x) != v.end();
find_if(...)
```

### Numeric

```cpp
long long s = accumulate(v.begin(), v.end(), 0LL);  // 0LL, not 0!
partial_sum(...);
iota(v.begin(), v.end(), 0);          // 0,1,2,...
gcd(a,b); lcm(a,b);                   // C++17 <numeric>
```

### Prefix sums, coordinate compression

```cpp
vector<long long> pref(n+1);
for (int i = 0; i < n; i++) pref[i+1] = pref[i] + a[i];
// sum [l, r] = pref[r+1] - pref[l]

// coordinate compression
vector<long long> vals = a;
sort(vals.begin(), vals.end());
vals.erase(unique(vals.begin(), vals.end()), vals.end());
int id = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
```

### LIS in O(n log n)

```cpp
vector<int> tails;
for (int x : a) {
    // lower_bound -> strict LIS; upper_bound -> non-decreasing
    auto it = lower_bound(tails.begin(), tails.end(), x);
    if (it == tails.end()) tails.push_back(x);
    else *it = x;
}
```

### Dijkstra

```cpp
priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
dist[s] = 0; pq.push({0, s});
while (!pq.empty()) {
    auto [d, u] = pq.top(); pq.pop();
    if (d != dist[u]) continue;       // stale entry
    for (auto [v, w] : adj[u])
        if (d + w < dist[v]) {
            dist[v] = d + w;
            pq.push({dist[v], v});
        }
}
```

---

## 4. Strings

```cpp
string s;
s.substr(pos, len);
s.find("abc");                 // index or string::npos
s.rfind(...);
s.erase(pos, len);
s.insert(pos, str);
s.replace(pos, len, str);
reverse(s.begin(), s.end());
s += c;  s.push_back(c);
stoi(s); stoll(s); stod(s); to_string(x);

// char
isdigit(c); isalpha(c); islower(c); isupper(c);
tolower(c); toupper(c);        // cast via (unsigned char) for safety

// read a full line after numeric input
getline(cin >> ws, line);

// tokenize
stringstream ss(line);
string tok;
while (ss >> tok) { ... }
```

---

## 5. Bit / math utilities

```cpp
__builtin_popcount(x);        // int
__builtin_popcountll(x);      // long long
__builtin_ctz(x);             // trailing zeros (x != 0)
__builtin_clz(x);             // leading zeros (x != 0, UB for 0)
__builtin_parity(x);
__builtin_ffs(x);             // 1 + index of lowest set bit
```

```cpp
// __int128 (products up to ~1e36, works on GCC/Clang 64-bit)
__int128 x = (__int128)a * b;
void print128(__int128 x) {
    if (x == 0) { cout << 0; return; }
    if (x < 0) { cout << '-'; x = -x; }
    string s;
    while (x) { s.push_back('0' + x % 10); x /= 10; }
    reverse(s.begin(), s.end());
    cout << s;
}

// safe long long INF
const long long INF = (1LL << 62);
// common int INF trick
int dp[N]; memset(dp, 0x3f, sizeof dp);   // ~1.06e9 per int
```

---

## 6. PBDS (GCC only, not Apple Clang)

Ordered set with rank / k-th order statistic:

```cpp
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<int, null_type, less<int>, rb_tree_tag,
             tree_order_statistics_node_update> ordered_set;

ordered_set s;
s.insert(x);
s.order_of_key(x);        // count of elements < x (0-based rank)
*s.find_by_order(k);      // k-th smallest (0-based)
```

---

## 7. Classic gotchas

1. **`multiset::erase(x)` removes all copies** — use `erase(find(x))` to remove one.
2. **`map[k]` inserts** if absent — use `find()`/`count()`/`at()` when you only want to query.
3. **Comparator must be strict weak ordering**: return `a < b`, never `a <= b`, or `sort` crashes.
4. **Overflow**: `1LL * a * b`, `accumulate(..., 0LL)`.
5. **`lower_bound`/`upper_bound` on `set/map`** must be member functions for O(log n).
6. **Erasing while iterating vector**: use the returned iterator:
   ```cpp
   for (auto it = v.begin(); it != v.end(); ) {
       if (bad) it = v.erase(it); else ++it;
   }
   ```
7. **`priority_queue` has no `erase`** — use lazy deletion (check stale distances) or a multiset.
8. **`vector` reallocation invalidates pointers/iterators/references** — `reserve` when needed.
9. **`unordered_map` worst-case is O(n)** — custom hash + `reserve` for adversarial tests.
10. **`vector<bool>` is packed** — avoid unless you want bit packing; prefer `vector<char>` or `bitset`.
11. **Mixing `scanf`/`printf` with `cin` after `sync_with_stdio(false)`** is unsafe — pick one.
12. **`char` may be signed**; pass `(unsigned char)` to `<cctype>` functions.
13. **`sqrt` precision**: for integer sqrt, start from `sqrtl` and adjust:
    ```cpp
    long long r = sqrtl((long double)x);
    while ((r+1)*(r+1) <= x) ++r;
    while (r*r > x) --r;
    ```
14. **`std::abs(LLONG_MIN)` is UB**; use `llabs` / careful arithmetic.
15. **`bits/stdc++.h` + PBDS unavailable on Apple Clang** — use explicit headers, `g++-14`, or replace ordered_set with a Fenwick tree.

---

## 8. Suggested 10–14 day refresh plan

Focus on **speed and pattern recognition**, not re-deriving theory.

| Days | Focus | Practice |
|---|---|---|
| 1–2 | vectors, pairs, sort, `lower_bound`, prefix sums | CSES Sorting & Searching (first ~10) |
| 3–4 | set/map/multiset, `priority_queue`, custom comparators | Codeforces Div. 3 B/C |
| 5–6 | stack/queue/deque, two pointers, sliding window | AtCoder ABC C/D |
| 7–8 | binary search on answer, greedy + sorting | CF 1200–1400 rated |
| 9–10 | DP with STL (knapsack, LIS, LCS) | CSES DP section |
| 11–14 | graphs: BFS/DFS/Dijkstra/DSU/toposort | CSES Graphs, AtCoder ABC E |

Daily routine: 3–4 problems, ~45–60 min each, then read the editorial.
For the job switch, balance with **LeetCode 150** (arrays, strings, hashing, trees, graphs, heaps)
and CS fundamentals (OS, DBMS, networking).
