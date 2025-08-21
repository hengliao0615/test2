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
    const ll inf=1e9+5;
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
    ll tar=-1;

    map<pll, ll> mp;

    void dfs(ll cur){
        if(visited[cur]) return;
        visited[cur]=1;
        for(auto &[it, id]:adj[cur]){
            dfs(it);
        }
    }

    void dfs2(ll cur, ll pid){
        if(visited[cur]) return;
        visited[cur]=1;
        if(cur==tar){
            ll f[2]={-1, -1};
            for(auto &[it, id]:adj[cur]){
                if((id^pid)<=1) continue;
                if(f[0]==-1){
                    f[0]=id;
                }
                else{
                    f[1]=id;
                    break;
                }
            }
            vv.pb(f[0]);
            vv.pb(f[0]^1);
            vv.pb(f[1]);
            vv.pb(f[1]^1);
            vv.pb(f[0]^1);
            vv.pb(f[0]);
            vv.pb(f[1]^1);
            vv.pb(f[1]);
            good=1;
            return;
        }
        for(auto &[it, id]:adj[cur]){
            stk.pb(id);
            dfs2(it, id);
            if(good) return;
            stk.pop_back();
        }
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
        mp[{U[i], V[i]}]=i;
    }
    if(adj[0].size()>=2){
        vll ans;
        ans.pb(mp[{0, 1}]);
        ans.pb(mp[{1, 0}]);
        ans.pb(mp[{0, 2}]);
        ans.pb(mp[{2, 0}]);
        ans.pb(mp[{1, 0}]);
        ans.pb(mp[{0, 1}]);
        ans.pb(mp[{2, 0}]);
        ans.pb(mp[{0, 2}]);
        return ans;
    }
    return false;
    // dfs(0);
    // if(!good) return false;
    // vll ans;
    // vll tep;
    // for(auto &it:stk){
    //     if(im2[it]) break;
    //     ans.pb(it);
    //     tep.pb(it);
    // }
    // reverse(vv.begin(), vv.end());
    // for(auto &it:vv){
    //     ans.pb(it);
    // }
    // for(auto &it:vv){
    //     ans.pb(it^1);
    // }
    // reverse(vv.begin(), vv.end());
    // for(auto &it:vv){
    //     ans.pb(it);
    // }
    // for(auto &it:vv){
    //     ans.pb(it^1);
    // }
    // reverse(tep.begin(), tep.end());
    // for(auto &it:tep){
    //     ans.pb(it);
    // }
    // return ans;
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

