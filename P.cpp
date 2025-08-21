#include<bits/stdc++.h>
using namespace std;
#define int long long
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
void __print(int x) {cerr << x;}
void __print(float x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(long double x) {cerr << x;}
void __print(char x) {cerr << '\'' << x << '\'';}
void __print(const char *x) {cerr << '\"' << x << '\"';}
void __print(const string &x) {cerr << '\"' << x << '\"';}
void __print(bool x) {cerr << (x ? "true" : "false");}

template<typename T, typename V>
void __print(const pair<T, V> &x) {cerr << '{'; __print(x.first); cerr << ','; __print(x.second); cerr << '}';}
template<typename T>
void __print(const T &x) {int f = 0; cerr << '{'; for (auto &i: x) cerr << (f++ ? "," : ""), __print(i); cerr << "}";}
void _print() {cerr << "]\n";}
template <typename T, typename... V>
void _print(T t, V... v) {__print(t); if (sizeof...(v)) cerr << ", "; _print(v...);}
#ifdef local
void CHECK();
void setio(){
    freopen("/Users/iantsai/cpp/input.txt","r",stdin);
    freopen("/Users/iantsai/cpp/output.txt","w",stdout);
}
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
#else
void setio(){}
#define debug(x...)
#endif
#define TOI_is_so_de ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);setio();
const int mxn = 6e5 + 5, inf = 1e18;
vector<int>tmp, tmp2;
struct line{
        int m, c;
        int operator()(int x){
            return m * x + c;
        }
};
struct lichao{
    line seg[4 * mxn];
    void build(int l, int r, int id){
        seg[id] = {0, 0};
        if(l == r) return;
        int mm = l + r >> 1;
        build(l, mm, id * 2);
        build(mm + 1, r, id * 2 + 1);
    }
    void m(int l, int r, int id, line x){
        if(l == r){
            if(x(tmp[l]) >= seg[id](tmp[l])) seg[id] = x;
            return;
        }
        int mm = l + r >> 1;
        if(seg[id].m < x.m){
            swap(seg[id], x);
        }
        if(seg[id](tmp[mm]) <= x(tmp[mm])){
            swap(seg[id], x);
            m(mm + 1, r, id * 2 + 1, x);
        }
        else{
            m(l, mm, id * 2, x);
        }
    }
    void ins(int l, int r, int id, int ql, int qr, line x){
        if(qr < l or r < ql) return;
        if(ql <= l and r <= qr){
            debug(l, r, id);
            m(l, r, id, x);
            return;
        }
        int mm = l + r >> 1;
        ins(l, mm, id * 2, ql, qr, x);
        ins(mm + 1, r, id * 2 + 1, ql, qr, x);
    }
    int q(int l, int r, int id, int p){
        if(l == r){
            return seg[id](tmp[p]);
        }
        int mm = l + r >> 1;
        if(p <= mm){
            return max(seg[id](tmp[p]), q(l, mm, id * 2, p));
        }
        else{
            return max(seg[id](tmp[p]), q(mm + 1, r, id * 2 + 1, p));
        }
    }
}tr;
struct segtree{
    int seg[4 * mxn], tag[4 * mxn];
    void build(int l, int r, int id){
        seg[id] = tag[id] = 0;
        if(l == r) return;
        int mm = l + r >> 1;
        build(l, mm, id * 2);
        build(mm + 1, r, id * 2 + 1);
    }
    void push(int id){
        seg[id * 2] += tag[id];
        seg[id * 2 + 1] += tag[id];
        tag[id * 2] += tag[id];
        tag[id * 2 + 1] += tag[id];
        tag[id] = 0;
    }
    void m(int l, int r, int id, int ql, int qr, int v){
        if(qr < l or r < ql) return;
        if(ql <= l and r <= qr){
            tag[id] += v;
            seg[id] += v;
            return;
        }
        push(id);
        int mm = l + r >> 1;
        m(l, mm, id * 2, ql, qr, v);
        m(mm + 1, r, id * 2 + 1, ql, qr, v);
        seg[id] = max(seg[id * 2], seg[id * 2 + 1]);
    }
    int q(int l, int r, int id, int ql, int qr){
        if(qr < l or r < ql) return -inf;
        if(ql <= l and r <= qr){
            return seg[id];
        }
        push(id);
        int mm = l + r >> 1;
        return max(q(l, mm, id * 2, ql, qr), q(mm + 1, r, id * 2 + 1, ql, qr));
    }
}tr2;
void solve(){
    int n, h, w;
    cin >> n >> h >> w;
    vector<array<int, 5>>vec;
    for(int i = 1; i <= n; i++){
        int u, d, l, r, c;
        cin >> u >> d >> l >> r >> c;
        swap(u, l);
        swap(d, r);
        vec.pb({u, d, l, r, c});
        tmp.pb(u);
        tmp.pb(d);
        tmp2.pb(l);
        tmp2.pb(r);
    }
    int q;
    cin >> q;
    vector<int>ask(q), ans(q);
    for(int i = 0; i < q; i++){
        cin >> ask[i];
        tmp.pb(ask[i]);
    }
    sort(all(tmp));
    sort(all(tmp2));
    tmp2.resize(unique(all(tmp2)) - tmp2.begin());
    tmp.resize(unique(all(tmp)) - tmp.begin());
    auto get = [&](int x){
        return lower_bound(all(tmp), x) - tmp.begin();
    };
    auto get2 = [&](int x){
        return lower_bound(all(tmp2), x) - tmp2.begin();
    };
    vector<array<int, 5>>in[sz(tmp)];
    vector<array<int, 3>>in2[sz(tmp)];
    tr.build(0, sz(tmp), 1);
    tr2.build(0, sz(tmp2), 1);
    vector<int>in3[sz(tmp)];
    for(int i = 0; i < n; i++){
        auto [u, d, l, r, c] = vec[i];
        int tu = get(u);
        int td = get(d);
        int tl = get2(l);
        int tr = get2(r);
        in[td].pb({tu, td, tl, tr, c});
        in2[tu].pb({tl, tr, (d - u + 1) * c});
    }
    for(int i = 0; i < q; i++){
        int oq = get(ask[i]);
        in3[oq].pb(i);
    }
    int m = sz(tmp2);
    for(int i = sz(tmp) - 1; i >= 0; i--){
        // cout<<"i: "<<i<<'\n';
        //debug(i, tmp[i]);
        for(auto [ql, qr, l, r, c] : in[i]){
            int mx = tr2.q(0, m, 1, l, r);
            chmax(mx, 0LL);
            // cout<<
            line x = {-c, mx + tmp[qr] * c + c};
            // debug(l, r, mx, ql, qr, tmp[qr], x(tmp[qr]), 0, m);
            tr.ins(0, sz(tmp), 1, ql, qr, {-c, mx + tmp[qr] * c + c});
            // cout<<"adding line "<<-c<<' '<<mx + tmp[qr] * c + c<<'\n';
        }
        for(auto [l, r, v] : in2[i]){
            //debug(sz(tmp2) - 1, l, r, v);
            tr2.m(0, m, 1, l, r, v);
        }
        
        for(auto id : in3[i]){
            // debug(i, id);
            // cout<<"id: "<<id<<'\n';
            // cout<<tr2.seg[1]<<' '<<tr.q(0, sz(tmp), 1, i)<<'\n';
            ans[id] = max(tr2.seg[1], tr.q(0, sz(tmp), 1, i));
            //debug(tr2.seg[1], tr.q(0, sz(tmp2) - 1, 1, tmp[i]));
        }
    }
    for(int i = 0; i < q; i++){
        cout << ans[i] << '\n';
    }
}
signed main(){
    TOI_is_so_de;
    int t = 1;
    //cin >> t;
    while(t--){
        solve();
    }
    #ifdef local
    CHECK();
    #endif
}
/*
input:
 
*/
#ifdef local
void CHECK(){
    cerr << "\n[Time]: " << 1000.0 * clock() / CLOCKS_PER_SEC << " ms.\n";
    function<bool(string,string)> compareFiles = [](string p1, string p2)->bool {
        std::ifstream file1(p1);
        std::ifstream file2(p2);
        if(!file1.is_open() || !file2.is_open()) return false;
        std::string line1, line2;
        while (getline(file1, line1) && getline(file2, line2)) {
            if (line1 != line2)return false;
        }
        int cnta = 0, cntb = 0;
        while(getline(file1,line1))cnta++;
        while(getline(file2,line2))cntb++;
        return cntb - cnta <= 1;
    };
    bool check = compareFiles("output.txt","expected.txt");
    if(check) cerr<<"ACCEPTED\n";
    else cerr<<"WRONG ANSWER!\n";
}
#else
#endif


