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
const int inf = 1e18;
void solve(){
    int h, w, k;
    cin >> h >> w >> k;
    assert(h%2==1);
    assert(w%2==1);
    int n;
    cin >> n;
    vector<int>vec[w + 1];
    for(int i = 1; i <= n; i++){
        int x, y;
        cin >> x >> y;
        vec[y].pb(x);
    }
    int ans = 0;
    for(int i = 2; i <= w; i += 2){
        sort(all(vec[i]));
        vector<int> in_set(h+1);
        for(auto x : vec[i]){
            in_set[x]=1;
        }
        /*tmp.pb(0);
        sort(all(tmp));
        tmp.resize(unique(all(tmp)) - tmp.begin());
        if(tmp.back() > (h + 1) / 2)  tmp.pop_back();
        vector<int>dp(sz(tmp), inf);
        dp[0] = 0;*/
        vector<int>dp(h + 1, inf);
        dp[0] = 0;
        for(int j = 1; j <= h; j += 2){
            chmin(dp[j], (j == 1 ? 0 : dp[j - 2]) + in_set[j]);
            if(j > 1){
                chmin(dp[j], (j > 3 ? dp[j - 4] : 0) + in_set[j-1] * 2);
            }
        }
        ans += dp.back();
        debug(dp, tmp, st);
    }
    if(k < (h + 1) / 2){
        cout << -1 << '\n';
    }
    else{
        k -= (h + 1) / 2;
        if(ans >= k){
            cout << max(0LL, (h + 1) / 2 * ((w + 1) / 2 - 1) + ans - k * 2) << '\n';
        }
        else{
            // k -= ans;
            cout << max(0LL, (h + 1) / 2 * ((w + 1) / 2 - 1) - k) << '\n';
        }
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



