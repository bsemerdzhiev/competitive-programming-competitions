#include <bits/stdc++.h>

using namespace std;

using pi = std::pair<int32_t, int32_t>;
using pl = std::pair<int64_t, int64_t>;
using vi = std::vector<int32_t>;
using vl = std::vector<int64_t>;
using vpi = std::vector<pi>;
using vpl = std::vector<pl>;
using str = std::string;
using db = double;
using ld = long double;

// templates
#define tcT template <class T
#define tcTU tcT, class U
#define tcTUU tcT, class... U

// pairs
#define mp make_pair
#define f first
#define s second

// loops
#define FOR(i, a, b) for (int32_t i = (a); i < (b); i++)
#define ROF(i, a, b) for (int32_t i = (b) - 1; i >= (a); i--)
#define trav(a, x) for (auto &(a) : (x))

// vectors
#define sz(a) (int32_t)(a).size()
#define all(x) (x).begin(), (x).end()
#define sor(x) sort(all(x))
#define rsz resize
#define ins insert
#define ft front()
#define bk back()
#define pf push_front
#define pb push_back
#define eb emplace_back
#define lb lower_bound
#define ub upper_bound

const int32_t MOD = 1e9 + 7;
const int32_t MAXN = 2e3 + 5;
const int64_t INF = 1e18;
const double PI = acos(-1);
const int32_t tSZ = (1 << 21);
const int32_t dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1}; // for grid problems
mt19937 rng((uint32_t)chrono::steady_clock::now().time_since_epoch().count());

constexpr int pcnt(int x) { return __builtin_popcount(x); } // number of bits

namespace MO {
int32_t add(int64_t x, int64_t y) {
  return ((x % MOD) + (y % MOD) + MOD) % MOD;
}
int32_t mul(int64_t x, int64_t y) { return ((x % MOD) * (y % MOD)) % MOD; }

int32_t pow(int32_t x, int32_t y) {
  int32_t res = 1;

  while (y) {
    if (y & 1) {
      res = mul(res, x);
    }
    x = mul(x, x);
    y >>= 1;
  }
  return res;
}

int32_t inverse(int32_t x) { return pow(x, MOD - 2); }
}; // namespace MO

// input
tcT > void re(complex<T> &c);
tcTU > void re(pair<T, U> &p);
tcT > void re(vector<T> &v);

tcT > void re(T &x) { cin >> x; }
void re(db &d) {
  str t;
  cin >> t;
  d = stod(t);
}
void re(ld &d) {
  str t;
  cin >> t;
  d = stold(t);
}
tcTUU > void re(T &x, U &...u) {
  re(x);
  re(u...);
}

tcT > void re(complex<T> &x) {
  T a, b;
  re(a, b);
  x = {a, b};
}
tcTU > void re(pair<T, U> &p) { re(p.f, p.s); }
tcT > void re(vector<T> &v) { trav(x, v) re(x); }

// to string
#define ts to_string
str ts(char c) { return str(1, c); }
str ts(const char *s) { return (str)s; }
str ts(str s) { return s; }
str ts(bool x) { return x ? "YES" : "NO"; }

// output
tcT > void pr(const T &x) { cout << ts(x); }
tcTUU > void pr(const T &t, const U &...u) {
  pr(t);
  pr(u...);
}
void ps() { pr("\n"); }
tcTUU > void ps(const T &t, const U &...u) {
  pr(t);
  if (sizeof...(u)) {
    pr(" ");
  }
  ps(u...);
}

void setIn(const str &f_name) { freopen(f_name.c_str(), "r", stdin); }
void setOut(const str &f_name) { freopen(f_name.c_str(), "w", stdout); }
void unsyncIO() { cin.tie(0)->sync_with_stdio(false); }
void setIO(str st = "") {
  unsyncIO();
  if (sz(st)) {
    setIn(st + ".in"), setOut(st + ".out");
  }
}

// DEBUG
void DBG() { cerr << "]\n"; }
tcTUU > void DBG(const T &t, const U &...u) {
  cerr << ts(t);
  if (sizeof...(u)) {
    cerr << ", ";
  }
  DBG(u...);
}

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace __gnu_pbds;

using OrderTreeType =
    tree<pair<int64_t, int>, null_type, less<pair<int64_t, int>>, rb_tree_tag,
         tree_order_statistics_node_update>;

int32_t n;
int32_t a[MAXN];
vector<vector<int32_t>> graph;
vector<int32_t> visited;
vector<int32_t> levels;

vector<int32_t> my_q;

bool bfs(int32_t v) {
  int32_t L = 0, R = 0;
  // my_q.clear();

  // queue<int32_t> q;

  // q.push(v);
  my_q[R++] = v;
  levels.assign(n, -1);
  levels[v] = 0;

  while (L < R) {
    auto x = my_q[L++];

    for (auto nxt : graph[x]) {
      if (levels[nxt] != -1 || visited[nxt])
        continue;

      levels[nxt] = levels[x] + 1;
      my_q[R++] = nxt;
    }
  }

  FOR(i, 0, n) {
    if (!visited[i] && levels[i] == -1) {
      return false;
    }
  }
  return true;
}

void solve() {
  my_q.assign(n, 0);
  visited.assign(n, 0);
  vector<int32_t> prev_possible;

  for (int32_t i{0}; i < n; i++) {
    for (int32_t j{0}; j < n; j++) {
      if (i == j)
        continue;
      int32_t x2 = MO::add(a[i], -a[j]);

      int32_t x = MO::pow(x2, (MOD + 1) / 4);

      if (MO::mul(x, x) == x2) {
        graph[j].push_back(i);
      }
    }

    int32_t x = MO::pow(a[i], (MOD + 1) / 4);

    if (MO::mul(x, x) == a[i]) {
      prev_possible.push_back(i);
    }
  }

  vector<int32_t> fin_ans;

  while (true) {
    bool new_ones = false;

    for (auto x : prev_possible) {
      if (bfs(x)) {
        fin_ans.push_back(x);
        visited[x] = 1;
        new_ones = true;
        prev_possible.clear();

        FOR(i, 0, n) {
          if (levels[i] == 1 && !visited[i]) {
            prev_possible.push_back(i);
          }
        }

        break;
      }
    }
    if (!new_ones) {
      break;
    }
  }

  if (sz(fin_ans) != n) {
    ps(-1);
    return;
  }
  int32_t prev = 0;
  FOR(i, 0, n) {
    int32_t cur = MO::add(a[fin_ans[i]], -prev);

    int32_t x = MO::pow(cur, (MOD + 1) / 4);

    pr(x, " ");

    prev = a[fin_ans[i]];
  }
  ps();
}

int main() {
  setIO();

  size_t t;
  re(t);

  while (t--) {
    re(n);

    graph.assign(n, vector<int32_t>());

    FOR(i, 0, n) { re(a[i]); }

    solve();
  }

  return 0;
}
