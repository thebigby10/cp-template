/**
 * Competitive programming template
 * Compile (debug):  g++ -std=c++20 -O2 -g -DLOCAL -Wall -Wextra -Wshadow \
 *                       -fsanitize=address,undefined -D_GLIBCXX_DEBUG sol.cpp -o sol
 * Compile (submit): g++ -std=c++20 -O2 sol.cpp -o sol
 */
#include <bits/stdc++.h>
using namespace std;

// ---------------------------------------------------------------- types ----
using ll  = long long;
using ull = unsigned long long;
using ld  = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
template <class T> using minpq = priority_queue<T, vector<T>, greater<T>>;

// ------------------------------------------------------------ constants ----
constexpr int  INF  = 0x3f3f3f3f;                 // ~1.06e9, safe to add two
constexpr ll   LINF = 0x3f3f3f3f3f3f3f3fLL;       // ~4.6e18
constexpr int  MOD  = 1'000'000'007;
constexpr ld   EPS  = 1e-9L;
const int dx[] = {-1, 0, 1, 0}, dy[] = {0, 1, 0, -1};   // 4-dir grid moves

// --------------------------------------------------------------- macros ----
#define all(x)  (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x)   ((int)(x).size())

// ---------------------------------------------------------------- debug ----
// dbg(a, b, c) prints line number, expressions and values to cerr.
// Compiles to nothing without -DLOCAL, so it is safe to leave in on submit.
#ifdef LOCAL
template <class T, class = decltype(begin(declval<T>())),
          class = enable_if_t<!is_same_v<decay_t<T>, string>>>
ostream& operator<<(ostream&, const T&);

template <class A, class B>
ostream& operator<<(ostream& os, const pair<A, B>& p) {
    return os << '(' << p.first << ", " << p.second << ')';
}

template <class T, class, class>
ostream& operator<<(ostream& os, const T& c) {
    os << '{';
    bool first = true;
    for (const auto& x : c) { if (!first) os << ", "; os << x; first = false; }
    return os << '}';
}

inline void _dbg() { cerr << '\n'; }
template <class H, class... T>
void _dbg(const H& h, const T&... t) {
    cerr << ' ' << h;
    if (sizeof...(t)) cerr << ',';
    _dbg(t...);
}
#define dbg(...) (cerr << "[" << __LINE__ << "] " << #__VA_ARGS__ << " =", _dbg(__VA_ARGS__))
#else
#define dbg(...) ((void)0)
#endif

// ------------------------------------------------------------- utilities ---
template <class T> bool ckmin(T& a, const T& b) { return b < a ? (a = b, true) : false; }
template <class T> bool ckmax(T& a, const T& b) { return a < b ? (a = b, true) : false; }

ll power(ll b, ll e, ll m = MOD) {              // b^e mod m, e >= 0
    ll r = 1 % m;
    b %= m; if (b < 0) b += m;
    for (; e > 0; e >>= 1, b = b * b % m)
        if (e & 1) r = r * b % m;
    return r;
}

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rnd(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }

// ---------------------------------------------------------------- solve ----
void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int& x : a) cin >> x;

    dbg(n, a);

    cout << n << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    cin >> T;              
    while (T--) solve();

    return 0;
}
