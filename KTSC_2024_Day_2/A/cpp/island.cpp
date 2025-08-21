#include "island.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef int ll;

const ll mxN=2e5+5;

vll adj[mxN];

void construct_two_trees(int n, std::vector<int> u, std::vector<int> v){
    set<pll> st;
    vll deg(n);
    vector<bool> bad(n);
    for(ll i=0;i<n;i++){
        adj[i].pb((i-1+n)%n);
        adj[i].pb((i+1)%n);
    }
    for(ll i=0;i<n-3;i++){
        adj[u[i]].pb(v[i]);
        adj[v[i]].pb(u[i]);
    }
    for(ll i=0;i<n;i++){
        deg[i]=adj[i].size();
        st.insert({(ll) adj[i].size(), i});
    }
    vector<array<ll, 2>> re1, re2;
    while(st.size()>3){
        pll tep=*st.begin();
        st.erase(tep);
        assert(tep.F==2);
        ll cur=tep.S;
        bad[cur]=1;
        bool done=0;
        for(auto &it:adj[cur]){
            if(!bad[it]){
                if(!done){
                    re1.pb({it, cur});
                }
                else{
                    re2.pb({it, cur});
                }
                done=1;
                st.erase({deg[it], it});
                deg[it]--;
                st.insert({deg[it], it});
            }
        }
    }
    vll vv(3);
    ll pt=0;
    while(!st.empty()){
        pll tep=*st.begin();
        st.erase(tep);
        vv[pt]=tep.S;
        pt++;
    }
    ll dick=add_vertex(vv[0], vv[1], vv[2]);
    re1.pb({vv[0], dick});
    re1.pb({vv[0], vv[1]});
    re1.pb({vv[2], dick});
    re2.pb({vv[1], dick});
    re2.pb({vv[2], vv[1]});
    re2.pb({vv[2], vv[0]});
    report(re1);
    report(re2);
}
