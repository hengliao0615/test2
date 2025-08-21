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
vll adj2[mxN];
ll dp[mxN][2];
ll dp2[mxN][2];
bool visited[mxN];
bool instack[mxN];
bool done[mxN];
bool incycle[mxN];

void dfs(ll cur){
    done[cur]=1;
    dp[cur][0]=0;
    dp[cur][1]=0;
    if(a[cur]!=cur) dp[cur][0]+=c[cur];
    for(auto &chd:adj[cur]){
        if(incycle[chd]) continue;
        dfs(chd);
        dp[cur][0]+=min(dp[chd][0], dp[chd][1]);
        dp[cur][1]+=dp[chd][0];
    }
}

void dfs2(ll cur){
    instack[cur]=1;
    dp2[cur][0]=dp[cur][0];
    dp2[cur][1]=dp[cur][1];
    for(auto &chd:adj2[cur]){
        if(instack[chd]) continue;
        dfs2(chd);
        dp2[cur][0]+=min(dp2[chd][0], dp2[chd][1]);
        dp2[cur][1]+=dp2[chd][0];
    }
    instack[cur]=0;
}

void solve(){
    memset(done, 0, sizeof(done));
    memset(visited, 0, sizeof(visited));
    memset(instack, 0, sizeof(instack));
    memset(incycle, 0, sizeof(incycle));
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
    ll ans=0;
    for(ll i=0;i<n;i++){
        if(a[i]==i){
            dfs(i);
            ans+=min(dp[i][0], dp[i][1]);
        }
    }
    
    for(ll i=0;i<n;i++){
        if(done[i]) continue;
        queue<ll> q;
        ll cur=i;
        while(!visited[cur]){
            q.push(cur);
            visited[cur]=1;
            cur=a[cur];
        }
        // cout<<"dealing with "<<i<<'\n';
        // while(!q.empty()){
        //     cout<<q.front()<<' ';
        //     q.pop();
        // }
        // cout<<'\n';
        // cout<<"cur: "<<cur<<'\n';
        while(q.front()!=cur){
            q.pop();
        }
        // while(!q.empty()){
        //     cout<<q.front()<<' ';
        //     q.pop();
        // }
        // cout<<'\n';
        vll v;
        while(!q.empty()){
            ll tep=q.front(); q.pop();
            // dfs(tep);
            adj2[a[tep]].pb(tep);
            incycle[tep]=1;
            v.pb(tep);
        }
        for(auto &it:v){
            dfs(it);
        }
        dfs2(cur);
        ll tep=dp2[cur][0];
        dfs2(a[cur]);
        tep=min(tep, dp2[a[cur]][0]);
        ans+=tep;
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