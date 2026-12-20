// https://codeforces.com/problemset/problem/2289/F
// F. Problem from Malinovka
//
// Count ordered triples (x,y,z), 1 <= x,y,z <= n, with x*y*z a perfect square.
//
// Idea:
//   Let sqfree(m) be the squarefree kernel of m. Write every m <= n uniquely as
//   m = s * t^2 with s squarefree. Then xyz is a square iff
//       sqfree(x) * sqfree(y) * sqfree(z) is a square.
//   Since the kernels are squarefree, a prime must appear in exactly two of the
//   three kernels. Writing
//       a = u*v,  b = u*w,  c = v*w
//   gives a bijection between valid kernel triples (a,b,c) and triples of
//   pairwise coprime squarefree (u,v,w) with uv, uw, vw <= n.
//   Each kernel s is attained by cnt[s] = floor(sqrt(n/s)) numbers, so
//       answer = sum_{u,v,w pairwise coprime sqfree, uv,uw,vw <= n}
//                    cnt[uv] * cnt[uw] * cnt[vw].
//
//   Split by ordering. Because the three values are pairwise coprime:
//     - all distinct: sort u < v < w. Then vw is the largest pairwise product,
//       so the only constraint is v*w <= n. Each unordered triple gives 6 orders.
//     - two equal: only (1,1,x), x > 1, giving cnt[1]*cnt[x]^2, 3 orders each.
//     - all equal: only (1,1,1), giving cnt[1]^3.
//
//   For the all-distinct part we loop v <= sqrt(n), w in (v, n/v], u < v.
//   u and v are <= sqrt(n) <= 1000, so coprimality with u, v is tested with a
//   precomputed 168-bit mask of prime divisors <= 1000. Total work is ~O(n*sqrt n)
//   with a small constant.

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <cstring>
#include <cstdint>
#include <cmath>
using namespace std;

struct Mask {
    uint64_t w[3];
};

static int small_gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    vector<int> queries(t);
    int maxN = 0;
    for (int i = 0; i < t; i++) {
        cin >> queries[i];
        maxN = max(maxN, queries[i]);
    }

    // ---------- primes up to 1000 ----------
    const int PRIMELIM = 1000;
    vector<bool> isPrime(PRIMELIM + 1, true);
    isPrime[0] = isPrime[1] = false;
    vector<int> primes;
    for (int i = 2; i <= PRIMELIM; i++) {
        if (isPrime[i]) {
            primes.push_back(i);
            if ((long long)i * i <= PRIMELIM)
                for (int j = i * i; j <= PRIMELIM; j += i) isPrime[j] = false;
        }
    }

    // ---------- floor(sqrt(k)) table ----------
    vector<int> rt(maxN + 1);
    {
        int cur = 0;
        for (int i = 0; i <= maxN; i++) {
            while ((long long)(cur + 1) * (cur + 1) <= i) ++cur;
            rt[i] = cur;
        }
    }

    // ---------- squarefree flags ----------
    // A number is not squarefree iff some prime p <= sqrt(maxN) <= 1000 has p^2 | it.
    vector<char> sf(maxN + 1, 1);
    sf[0] = 0;
    for (int p : primes) {
        long long pp = 1LL * p * p;
        if (pp > maxN) break;
        for (long long m = pp; m <= maxN; m += pp) sf[(int)m] = 0;
    }

    // ---------- masks of prime divisors <= 1000 ----------
    // There are 168 primes <= 1000, fitting in 3 uint64 words.
    vector<Mask> masks(maxN + 1);
    memset(masks.data(), 0, sizeof(Mask) * (maxN + 1));
    for (int idx = 0; idx < (int)primes.size(); idx++) {
        int p = primes[idx];
        int word = idx >> 6;
        uint64_t bit = 1ULL << (idx & 63);
        for (int m = p; m <= maxN; m += p) masks[m].w[word] |= bit;
    }

    // ---------- lists of candidate u for each v ----------
    // u < v <= sqrt(maxN) <= 1000, u squarefree, gcd(u,v)=1.
    int vmax = rt[maxN];
    vector<vector<int>> ulist(vmax + 1);
    for (int v = 2; v <= vmax; v++) {
        auto &lst = ulist[v];
        for (int u = 1; u < v; u++) {
            if (!sf[u]) continue;
            if (small_gcd(u, v) == 1) lst.push_back(u);
        }
    }

    // ---------- answer each query ----------
    vector<int> cnt(maxN + 1, 0);
    for (int n : queries) {
        // cnt[s] = floor(sqrt(n/s)) for squarefree s, else 0
        long long eqSum = 0;  // sum_{x >= 2, sf} cnt[x]^2
        for (int s = 1; s <= n; s++) {
            if (sf[s]) {
                int v = rt[n / s];
                cnt[s] = v;
                if (s >= 2) eqSum += 1LL * v * v;
            } else {
                cnt[s] = 0;
            }
        }
        int c1 = cnt[1];  // floor(sqrt(n))

        long long T = 0;  // sum over 1 <= u < v < w pairwise coprime squarefree, v*w <= n
        long long lim = rt[n];
        vector<int> fuv;
        for (int v = 2; v <= lim; v++) {
            if (!sf[v]) continue;
            const auto &us = ulist[v];
            int sz = (int)us.size();
            if (sz == 0) continue;

            fuv.resize(sz);
            for (int j = 0; j < sz; j++) fuv[j] = cnt[us[j] * v];

            const Mask vm = masks[v];
            int maxw = n / v;
            for (int w = v + 1; w <= maxw; w++) {
                if (!sf[w]) continue;
                const Mask &wm = masks[w];
                // gcd(v,w) == 1 ?
                if ((vm.w[0] & wm.w[0]) | (vm.w[1] & wm.w[1]) | (vm.w[2] & wm.w[2]))
                    continue;

                uint64_t w0 = wm.w[0], w1 = wm.w[1], w2 = wm.w[2];
                long long inner = 0;
                for (int j = 0; j < sz; j++) {
                    int u = us[j];
                    const Mask &um = masks[u];
                    // gcd(u,w) == 1 ? (u and w squarefree already)
                    if (((um.w[0] & w0) | (um.w[1] & w1) | (um.w[2] & w2)) == 0) {
                        inner += 1LL * fuv[j] * cnt[u * w];
                    }
                }
                if (inner) T += inner * cnt[v * w];
            }
        }

        long long answer = 6LL * T + 3LL * c1 * eqSum + 1LL * c1 * c1 * c1;
        cout << answer << '\n';
    }
    return 0;
}
