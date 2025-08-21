#include <bits/stdc++.h>
#ifdef local
#else
// #include "virus.h"
#endif
using namespace std;
#define F first
#define S second
#define all(x) x.begin(),x.end()
#define pii pair<int,int>
#define pb push_back
#define sz(x) (int)(x.size())
#define chmin(x,y) x=min(x,y)
#define chmax(x,y) x=max(x,y)
#define vi vector<int>
#define vp vector<pii>
#define vvi vector<vi>
#define ykh mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count())
#define __lg(x) 63-__builtin_clzll(x)
#define pow2(x) (1LL<<x)
void __print(int x) {
    cerr << x;
}
void __print(float x) {
    cerr << x;
}
void __print(double x) {
    cerr << x;
}
void __print(long double x) {
    cerr << x;
}
void __print(char x) {
    cerr << '\'' << x << '\'';
}
void __print(const char *x) {
    cerr << '\"' << x << '\"';
}
void __print(const string &x) {
    cerr << '\"' << x << '\"';
}
void __print(bool x) {
    cerr << (x ? "true" : "false");
}

template<typename T, typename V>
void __print(const pair<T, V> &x) {
    cerr << '{';
    __print(x.first);
    cerr << ',';
    __print(x.second);
    cerr << '}';
}
template<typename T>
void __print(const T &x) {
    int f = 0;
    cerr << '{';

    for (auto &i : x)
        cerr << (f++ ? "," : ""), __print(i);

    cerr << "}";
}
void _print() {
    cerr << "]\n";
}
template <typename T, typename... V>
void _print(T t, V... v) {
    __print(t);

    if (sizeof...(v))
        cerr << ", ";

    _print(v...);
}
#ifdef local
void CHECK();
void setio() {
    freopen("/Users/iantsai/cpp/input.txt", "r", stdin);
    freopen("/Users/iantsai/cpp/output.txt", "w", stdout);
}
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
#else
void setio() {}
#define debug(x...)
#endif
#define TOI_is_so_de ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);setio();
#define ll long long
const int mxn = 1e5 + 5;
const int inf = 2e9;
vector<int>adj[mxn], id[mxn], a, b, d, c, p;
bool vis[mxn];
int cnt[mxn];
vector<pii>pa1[mxn], pa2[mxn];
void cnt_sz(int v, int pa) {
    cnt[v] = 1;

    for (auto u : adj[v]) {
        if (vis[u] or u == pa)
            continue;

        cnt_sz(u, v);
        cnt[v] += cnt[u];
    }
}
int find(int v, int pa, int tar) {
    for (auto u : adj[v]) {
        if (u == pa or vis[u])
            continue;

        if (cnt[u] * 2 > tar)
            return find(u, v, tar);
    }

    return v;
}
multiset<pii>st[mxn], st2[mxn];
void dfs(int v, int pap, int top, int dep) {
    st[top].insert({dep, v});
    pa2[v].pb({top, dep});

    for (auto u : adj[v]) {
        if (vis[u] or u == pap)
            continue;

        dfs(u, v, top, dep + 1);
    }
}
void cd(int v) {
    cnt_sz(v, v);
    v = find(v, v, cnt[v]);
    vis[v] = 1;
    dfs(v, v, v, 0);

    for (auto u : adj[v]) {
        if (vis[u])
            continue;

        cd(u);
    }
}
vector<int> find1(int v) {
    vector<int>res;

    for (auto [u, dep] : pa1[v]) {
        if (d[v] - dep < 0)
            continue;

        auto it = st[u].begin();

        while (sz(st[u]) and d[v] - it->F - dep >= 0) {
            res.pb(it->S);
            it = st[u].erase(it);
        }
    }

    sort(all(res));
    res.resize(unique(all(res)) - res.begin());
    return res;
}
vector<int> find2(int v) {
    vector<int>res;

    for (auto [u, dep] : pa2[v]) {
        auto it = st2[u].begin();

        while (sz(st2[u]) and it->F >= dep) {
            res.pb(it->S);
            it = st2[u].erase(it);
        }
    }
    sort(all(res));
    res.resize(unique(all(res)) - res.begin());
    return res;
}
vector<ll> find_spread(int n, int m, vector<int> A, vector<int> B, vector<int> P, vector<int> D,
                       vector<int> C) {
    a = A, b = B, d = D, c = C, p = P;

    for (int i = 0; i + 1 < n; i++) {
        adj[a[i]].pb(b[i]);
        adj[b[i]].pb(a[i]);
    }

    for (int i = 0; i < m; i++) {
        id[p[i]].pb(i);
    }

    cd(0);

    for (int i = 0; i < m; i++) {
        for (auto [pap, dep] : pa2[P[i]]) {
            pa1[i].pb({pap, dep});

            if (d[i] >= dep)
                st2[pap].insert({d[i] - dep, i});
        }
    }

    for (int i = 0; i < n; i++) {
        debug(st[i], st2[i]);
    }

    vector<ll>res(m, inf);
    res[0] = 0;
    priority_queue<pii, vector<pii>, greater<pii>>pq;
    vector<int>diaov = find1(0);
    debug(diaov);

    for (auto x : diaov) {
        pq.push({c[x], x});
    }

    vector<bool>diaob(n);

    while (sz(pq)) {
        auto [t, v] = pq.top();
        debug(t, v);
        pq.pop();

        if (diaob[v])
            continue;

        diaob[v] = 1;
        auto r = find2(v);

        cout<<"found "<<t<<' '<<v<<'\n';

        for (auto u : r) {
            if (t < res[u]) {
                res[u] = t;
                auto r2 = find1(u);

                for (auto k : r2) {
                    pq.push({c[k] + res[u], k});
                }
            }
        }
    }

    for (int i = 0; i < m; i++) {
        if (res[i] == inf)
            res[i] = -1;
    }

    return res;
}