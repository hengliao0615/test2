// #include "numbering.h"
#include <bits/stdc++.h>
 
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=2e6+5;
const ll inf=1e18;

vector<pll> adj[mxN];
vll adj2[mxN];
vll adj3[mxN];
ll ans;
ll dp[mxN];
ll sz[mxN];
ll n, m;
ll low[mxN];
ll id[mxN];
ll timer;
bool visited[mxN];
bool bridge[mxN];
ll g[mxN];

struct line{
    ll m, b;
    double xinter(const line &tar) const{
        return ((double) tar.b-b)/(m-tar.m);
    }

    ll f(ll x){
        return m*x+b;
    }
};  

ll c2(ll tar){
    return tar*(tar-1)/2;
}

void get_sz(ll cur, ll par){
    // sz[cur]=1;
    for(auto &chd:adj3[cur]){
        if(chd==par) continue;
        get_sz(chd, cur);
        sz[cur]+=sz[chd];
    }
}

void dfs(ll cur, ll par){
    dp[cur]=0;
    vector<line> stk;
    // line pre;
    for(auto &chd:adj3[cur]){
        if(chd==par) continue;
        dfs(chd, cur);
        dp[cur]=max(dp[cur], dp[chd]+sz[chd]*(sz[cur]-sz[chd]));
        ans=max(ans, dp[chd]+sz[chd]*(n-sz[chd]));
        while(stk.size()>=2 && stk[(ll) stk.size()-1].f(sz[chd])<stk[(ll) stk.size()-2].f(sz[chd])){
            stk.pop_back();
        }
        if(!stk.empty()){
            ans=max(ans, dp[chd]+sz[chd]*(n-sz[chd])+stk.back().f(sz[chd]));
        }
        line tep={-sz[chd], dp[chd]+sz[chd]*(n-sz[chd])};
        while(stk.size()>=2 && tep.xinter(stk[(ll) stk.size()-1])<tep.xinter(stk[(ll) stk.size()-2])){
            stk.pop_back();
        }
        if(!stk.empty() && tep.m==stk.back().m && stk.back().b>=tep.b){
            continue;
        }
        stk.pb(tep);
    }
}

void dfs2(ll cur, ll idx){
    // if(visited[cur]) return;
    id[cur]=timer;
    low[cur]=timer;
    timer++;
    visited[cur]=1;
    for(auto &[chd, i]:adj[cur]){
        if(i==idx) continue;
        if(visited[chd]){
            low[cur]=min(low[cur], id[chd]);
            continue;
        }
        dfs2(chd, i);
        if(low[chd]>id[cur]){
            bridge[i]=1;
        }
        low[cur]=min(low[cur], low[chd]);
    }
}   

void dfs3(ll cur){
    if(visited[cur]) return;
    visited[cur]=1;
    g[cur]=timer;
    sz[g[cur]]++;
    for(auto &it:adj2[cur]){
        dfs3(it);
    }
}
 
bool compare(ll a, ll b){
    return sz[a]>sz[b];
}

long long max_diversity(int N, int M, vector<int> u, vector<int> v) {
    n=N; m=M;
    for(ll i=0;i<m;i++){
        adj[u[i]].pb({v[i], i});
        adj[v[i]].pb({u[i], i});
    }
    timer=0;
    memset(visited, 0, sizeof(visited));
    dfs2(0, -1);
    for(ll i=0;i<m;i++){
        if(!bridge[i]){
            adj2[u[i]].pb(v[i]);
            adj2[v[i]].pb(u[i]);
        }
    }
    memset(visited, 0, sizeof(visited));
    memset(sz, 0, sizeof(sz));
    timer=0;
    for(ll i=0;i<n;i++){
        if(!visited[i]){
            dfs3(i);
            timer++;
        }
    }
    for(ll i=0;i<m;i++){
        if(bridge[i]){
            adj3[g[u[i]]].pb(g[v[i]]);
            adj3[g[v[i]]].pb(g[u[i]]);
        }
    }
    ans=0;
    get_sz(0, -1);
    for(ll i=0;i<timer;i++){
        sort(adj3[i].begin(), adj3[i].end(), compare);
    }
    dfs(0, -1);
    return ans;
}
