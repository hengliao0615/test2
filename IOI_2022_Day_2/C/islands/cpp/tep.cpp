#include "islands.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

namespace{
    const ll mxN=1e5+5;
    ll n, m;
    vector<pll> adj[mxN];
    bool visited[mxN];
    bool instack[mxN];
    bool good=0;
    // vector<pll> stk;
    bool im[mxN], im2[mxN];
    bool stop=1;
    ll pos;
    ll dp[mxN];
    vll vv;
    vll stk;

    void dfs(ll cur){
        if(visited[cur]) return;
        visited[cur]=1;
        instack[cur]=1;
        for(auto &[v, id]:adj[cur]){
            if(instack[v]){
                im[cur]=1;
                im2[id]=1;
                vv.pb(id);
                stk.pb(id);
                stop=0;
                good=1;
                pos=v;
                return;
            }
            stk.pb(id);
            dfs(v);
            if(good){
                if(!stop){
                    im[cur]=1;
                    im2[id]=1;
                    vv.pb(id);
                    if(pos==cur){
                        stop=1;
                    }
                }                
                return;
            }
            stk.pop_back();
        }
        instack[cur]=0;
    }

    void dfs2(ll cur){
        if(visited[cur]) return;
        visited[cur]=1;
        instack[cur]=1;
        if(im[cur]) dp[cur]=1;
        for(auto &[v, id]:adj[cur]){
            if(instack[v]){
                good=1;
                return;
            }
            dfs2(v);
            dp[cur]+=dp[v];
            dp[cur]=min(dp[cur], 2);
        }
        instack[cur]=0;
    }

    void dfs3(ll cur){
        if(visited[cur]) return;
        visited[cur]=1;
        instack[cur]=1;
        // if(im[cur]) dp[cur]=1;
        for(auto &[v, id]:adj[cur]){
            if(instack[v]){
                good=1;
                return;
            }
            dfs3(v);
            // dp[cur]+=dp[v];
            // dp[cur]=min(dp[cur], 2);
        }
        instack[cur]=0;
    }
}

variant<bool, vector<int>> find_journey(
    int N, int M, vector<int> U, vector<int> V) {
    memset(visited, 0, sizeof(visited));
    memset(instack, 0, sizeof(instack));
    memset(im, 0, sizeof(im));
    memset(im2, 0, sizeof(im2));
    memset(dp, 0, sizeof(dp));
    n=N;
    m=M;    
    for(ll i=0;i<m;i++){
        adj[U[i]].pb({V[i], i});
    }
    dfs(0);
    if(!good) return false;
    vll ans;
    vll tep;
    for(auto &it:stk){
        if(im2[it]) break;
        ans.pb(it);
        tep.pb(it);
    }
    reverse(vv.begin(), vv.end());
    for(auto &it:vv){
        ans.pb(it);
    }
    for(auto &it:vv){
        ans.pb(it^1);
    }
    reverse(vv.begin(), vv.end());
    for(auto &it:vv){
        ans.pb(it);
    }
    for(auto &it:vv){
        ans.pb(it^1);
    }
    reverse(tep.begin(), tep.end());
    for(auto &it:tep){
        ans.pb(it);
    }
    return ans;
    // for(ll i=0;i<n;i++){
    //     adj[i].clear();
    // }
    // for(ll i=0;i<m;i++){
    //     if(!im2[i]) adj[U[i]].pb({V[i], i});
    // }
    // memset(visited, 0, sizeof(visited));
    // memset(instack, 0, sizeof(instack));
    // good=0;
    // dfs2(0);
    // if(dp[0]>=2){
    //     return true;
    // }
    // good=0;
    // memset(visited, 0, sizeof(visited));
    // memset(instack, 0, sizeof(instack));
    // for(ll i=0;i<n;i++){
    //     if(im[i]){
    //         dfs3(i);
    //     }
    // }
    // return good;
    // if(N==2) return false;
    // return true;
}

