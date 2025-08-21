#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=1e6+5;

ll n;
vll adj1[mxN], adj2[mxN];
ll sz1[mxN], sz2[mxN];
ll timer;
ll id1[mxN], id2[mxN];
ll val1[mxN], val2[mxN];

void dfs1(ll cur, ll par){
    sz1[cur]=1;
    id1[cur]=timer;
    val1[timer]=cur;
    timer++;
    for(auto &chd:adj1[cur]){
        if(chd==par) continue;
        dfs1(chd, cur);
        sz1[cur]+=sz1[chd];
    }
}

void dfs2(ll cur, ll par){
    sz2[cur]=1;
    id2[cur]=timer;
    val2[timer]=cur;
    timer++;
    for(auto &chd:adj2[cur]){
        if(chd==par) continue;
        dfs2(chd, cur);
        sz2[cur]+=sz2[chd];
    }
}

void solve(){
    cin>>n;
    for(ll i=0;i<n-1;i++){
        ll u, v;
        cin>>u>>v;
        adj1[u].pb(v);
        adj1[v].pb(u);
    }
    for(ll i=0;i<n-1;i++){
        ll u, v;
        cin>>u>>v;
        adj2[u].pb(v);
        adj2[v].pb(u);
    }
        for(ll i=1;i<=n;i++){
            timer=0;
            dfs1(i, 0);
            timer=0;
            dfs2(i, 0);
            ll ans=0;
            for(ll j=1;j<=n;j++){
                if(sz1[j]>sz2[j]){
                    ans++;
                }
            }
            cout<<ans<<' ';
        }
        cout<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}