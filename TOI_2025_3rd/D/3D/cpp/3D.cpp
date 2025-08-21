#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef int ll;

namespace{
    const ll mxN=2005;
    vll adj[mxN];
    ll c[mxN];
    ll cnt[mxN][3];

    vector<pll> v;
    // vector<pll> ran;

    set<pll> st;

    ll n, m;
    ll deg[mxN];

    bool upd(ll cur, ll tep){
        if(c[cur]!=-1) return true;
        if(tep!=-1){
            if(cnt[cur][tep]>0) return false;
            c[cur]=tep;
            v.pb({cur, tep});
            // ran.pb({cur, tep});
            st.erase({-deg[cur], cur});
            for(auto &it:adj[cur]){
                cnt[it][tep]++;
            }
            for(auto &it:adj[cur]){
                if(!upd(it, -1)){
                    return false;
                }
            }
            return true;
        }
        if(cnt[cur][0]>0 && cnt[cur][1]>0 && cnt[cur][2]>0){
            return false;
        }
        for(ll i=0;i<3;i++){
            bool good=1;
            for(ll j=0;j<3;j++){
                if(i==j) continue;
                if(cnt[cur][j]==0) good=0;
            }
            if(good){
                c[cur]=i;
                v.pb({cur, i});
                st.erase({-deg[cur], cur});
                for(auto &it:adj[cur]){
                    cnt[it][i]++;
                }

                for(auto &it:adj[cur]){
                    if(!upd(it, -1)){
                        return false;
                    }
                }
                return true;
            }
        }
        return true;
    }

    bool f(ll cur){
        for(ll i=0;i<3;i++){
            if(cnt[cur][i]==0){
                bool good=1;
                if(upd(cur, i)){
                    if(st.empty()){
                        return true;
                    }
                    pll tep=*st.begin();
                    // st.erase(tep);
                    if(!f(tep.S)){
                        good=0;
                    }
                }
                else{
                    good=0;
                }
                if(!good){
                    while(v.back().F!=cur){
                        ll node=v.back().F;
                        ll tepc=v.back().S;
                        for(auto &it:adj[node]){
                            cnt[it][tepc]--;
                        }
                        c[node]=-1;
                        st.insert({-deg[node], node});
                        v.pop_back();
                    }
                    for(auto &it:adj[cur]){
                        cnt[it][i]--;
                    }
                    c[cur]=-1;
                    st.insert({-deg[cur], cur});
                    v.pop_back();
                }
                else{
                    return true;
                }
            }
        }
        return false;
    }
}

vector<int> coloring(int N, const vector<int> &U, const vector<int> &V) {
    
    // double start=clock()/CLOCKS_PER_SEC;
    
    memset(cnt, 0, sizeof(cnt));
    memset(c, -1, sizeof(c));
    memset(deg, 0, sizeof(deg));

    n=N;
    m=U.size();
    for(ll i=0;i<m;i++){
        adj[U[i]].pb(V[i]);
        adj[V[i]].pb(U[i]);
        deg[U[i]]++;
        deg[V[i]]++;
    }

    for(ll i=0;i<n;i++){
        st.insert({-deg[i], i});
    }

    pll tep=*st.begin();
    if(f(tep.S)){
        vll re(n);
        for(ll i=0;i<n;i++){
            re[i]=c[i];
        }
        return re;
    }
    return vll(n, -1);
}

/*

ACCCD
DDADB
BCBDB
BDBBC
AACAD
CBADB
CBDDC
AADDC
BADDA
DCCBC

*/
