#include "evolution2.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

const ll mxN=1e4+5;

vll adj[mxN];
vll a[mxN];
ll sz[mxN];

bool comp(ll a, ll b){
    return compare(a, b)==1;
}

void dfs(ll cur, ll par){
    // a[cur].pb(cur);
    for(auto &chd:adj[cur]){
        if(chd==par) continue;
        dfs(chd, cur);
        vll tep;
        if(a[chd].size()>a[cur].size()){
            swap(a[chd], a[cur]);
        }
        ll lg=31-__builtin_clz((ll) a[cur].size());
        if(((ll) a[chd].size())*(lg-1)>(ll) a[chd].size()+(ll) a[cur].size()){
            ll pt=0;
            for(auto &it:a[chd]){
                while(pt<a[cur].size() && comp(a[cur][pt], it)){
                    tep.pb(a[cur][pt]);
                    pt++;
                }
                tep.pb(it);
            }
            while(pt<a[cur].size()){
                tep.pb(a[cur][pt]);
                pt++;
            }
            a[cur]=tep;
            continue;
        }
        ll pt=0;
        for(auto &it:a[chd]){
            ll lef=pt, rig=a[cur].size()-1;
            ll good=pt-1;
            while(lef<=rig){
                ll mid=(lef+rig)/2;
                if(comp(a[cur][mid], it)){
                    good=mid;
                    lef=mid+1;
                }
                else{
                    rig=mid-1;
                }
            }
            while(pt<=good){
                tep.pb(a[cur][pt]);
                pt++;
            }
            tep.pb(it);
        }
        while(pt<a[cur].size()){
            tep.pb(a[cur][pt]);
            pt++;
        }
        a[cur]=tep;
    }
    vll new_a;
    new_a.pb(cur);
    for(auto &it:a[cur]){
        new_a.pb(it);
    }
    a[cur]=new_a;
}

void dfs2(ll cur, ll par){
    sz[cur]=1;
    for(auto &chd:adj[cur]){
        if(chd==par) continue;
        dfs2(chd, cur);
        sz[cur]+=sz[chd];
    }
}

bool comp2(ll a, ll b){
    return sz[a]>sz[b];
}

vector<int> recover(int n, vector<int> u, vector<int> v) {
    for(ll i=0;i<n;i++){
        adj[i].clear();
        a[i].clear();
    }
    for(ll i=0;i<n-1;i++){
        adj[u[i]].pb(v[i]);
        adj[v[i]].pb(u[i]);
    }
    dfs2(0, -1);
    for(ll i=0;i<n;i++){
        sort(adj[i].begin(), adj[i].end(), comp2);
    }
    dfs(0, -1);
    vll re(n);
    for(ll i=0;i<n;i++){
        re[a[0][i]]=i;
    }
    return re;
}



/*

prefix < 0
suffix < 0
premax < cursum
sufmax < cursum


in interval

prefix always >0
cursum best

*/