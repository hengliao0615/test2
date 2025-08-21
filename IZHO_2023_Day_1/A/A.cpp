#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=2505;
const ll inf=1e9;

ll n, m;
string grid[mxN];
ll a[mxN][mxN];
ll pre[mxN][mxN];
ll lef[mxN][mxN];
ll rig[mxN][mxN];
ll mx[mxN];

void solve(){
    cin>>n>>m;
    for(ll i=0;i<n;i++){
        cin>>grid[i];
    }
    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            if(grid[i][j]=='X'){
                a[i][j]=-inf;
            }
            else{
                a[i][j]=(ll) grid[i][j]-'0';
            }
        }
    }
    pre[0][0]=0;
    for(ll i=0;i<=n;i++){
        pre[i][0]=0;
    }
    for(ll i=0;i<=m;i++){
        pre[0][i]=0;
    }
    for(ll i=1;i<=n;i++){
        for(ll j=1;j<=m;j++){
            pre[i][j]=pre[i-1][j]+pre[i][j-1]-pre[i-1][j-1]+a[i-1][j-1];
        }
    }
    auto getsum=[&](ll x1, ll y1, ll x2, ll y2){
        if(x1>x2 || y1>y2) return 0LL;
        return pre[x2+1][y2+1]-pre[x1][y2+1]-pre[x2+1][y1]+pre[x1][y1];
    };
    for(ll i=0;i<m;i++){
        mx[i]=0;
    }
    for(ll i=0;i<n;i++){
        vector<pll> stk;
        for(ll j=0;j<m;j++){
            if(a[i][j]==-inf){
                mx[j]=i+1;
            }
            while(!stk.empty() && stk.back().F<=mx[j]){
                stk.pop_back();
            }
            if(stk.empty()){
                lef[i][j]=getsum(mx[j], 0, i, j);
            }
            else{
                ll tep=stk.back().S;
                lef[i][j]=lef[i][tep]+getsum(mx[j], tep+1, i, j);
            }
            stk.pb({mx[j], j});
        }
    }
    ll ans=0;
    // for(ll i=0;i<n;i++){
    //     for(ll j=0;j<m;j++){
    //         cout<<lef[i][j]<<' ';
    //     }
    //     cout<<'\n';
    // }
    for(ll i=0;i<m;i++){
        mx[i]=0;
    }
    for(ll i=0;i<n;i++){
        vector<pll> stk;
        for(ll j=m-1;j>=0;j--){
            if(a[i][j]==-inf){
                mx[j]=i+1;
            }
            while(!stk.empty() && stk.back().F<=mx[j]){
                stk.pop_back();
            }
            if(stk.empty()){
                rig[i][j]=getsum(mx[j], j, i, m-1);
            }
            else{
                ll tep=stk.back().S;
                rig[i][j]=rig[i][tep]+getsum(mx[j], j, i, tep-1);
            }
            ans=max(ans, lef[i][j]+rig[i][j]-getsum(mx[j], j, i, j));
            stk.pb({mx[j], j});
        }
    }
    cout<<ans<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}