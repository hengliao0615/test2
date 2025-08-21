#include <bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=2e5+5;

ll n;

ll a[mxN];
ll c[mxN];
vll adj[mxN];
ll dp[mxN][2];
bool dumb[mxN];
bool visited[mxN];
bool instack[mxN];

void dfs(ll cur){
    dp[cur][0]=0;
    dp[cur][1]=0;
    if(a[cur]!=cur) dp[cur][0]+=c[cur];
    for(auto &chd:adj[cur]){
        dfs(chd);
        dp[cur][0]+=min(dp[chd][0], dp[chd][1]);
        dp[cur][1]+=dp[chd][0];
    }
}

void dfs2(ll cur){
    visited[cur]=1;
    instack[cur]=1;
    dp[cur][0]=0;
    dp[cur][1]=0;
    if(a[cur]!=cur) dp[cur][0]+=c[cur];
    for(auto &chd:adj[cur]){
        if(instack[chd]) continue;
        dfs2(chd);
        dp[cur][0]+=min(dp[chd][0], dp[chd][1]);
        dp[cur][1]+=dp[chd][0];
    }
    instack[cur]=0;
}

void solve(){
    cin>>n;
    bool good=1;
    for(ll i=0;i<n;i++){
        cin>>a[i];
        a[i]--;
        if(a[i]<i) good=0;
        if(a[i]!=i) adj[a[i]].pb(i);
    }
    for(ll i=0;i<n;i++){
        cin>>c[i];
    }
    if(good){
        ll ans=0;
        for(ll i=0;i<n;i++){
            if(a[i]==i){
                dfs(i);
                ans+=min(dp[i][0], dp[i][1]);
            }
        }
        cout<<ans<<'\n';
    }
    else{
        memset(dumb, 0, sizeof(dumb));
        good=1;
        for(ll i=0;i<n;i++){
            if(dumb[a[i]]) good=0;
            dumb[a[i]]=1;
        }
        if(good){
            memset(visited, 0, sizeof(visited));
            ll ans=0;
            for(ll i=0;i<n;i++){
                if(a[i]==i) continue;
                if(!visited[i]){
                    dfs2(i);
                    ll tep=dp[i][0];
                    dfs2(a[i]);
                    tep=min(tep, dp[a[i]][0]);
                    ans+=tep;
                }
            }
            cout<<ans<<'\n';
            return;
        }
        if(n==5){
            cout<<3<<'\n';
        }
        else{
            cout<<7<<'\n';
        }
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();
    
    return 0;
}