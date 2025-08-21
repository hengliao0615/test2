// #include "virus.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll mxN=1e5+5;
const ll LOG=18;

ll n, m;
vll adj[mxN];
ll d[mxN], p[mxN], c[mxN];
ll dis[mxN][LOG];
ll boss[mxN][LOG];
ll dis2[mxN][LOG];
ll boss2[mxN][LOG];
set<pll> s[mxN];
set<pll> s2[mxN];
ll sz[mxN];
bool done[mxN];
priority_queue<pll, vector<pll>, greater<pll>> pq;
ll ans[mxN];
vll v[mxN];
bool dumb[mxN];

void get_sz(ll cur, ll par){
    sz[cur]=1;
    for(auto &chd:adj[cur]){
        if(chd==par || done[chd]) continue;
        get_sz(chd, cur);
        sz[cur]+=sz[chd]; 
    }
}

ll get_cen(ll cur, ll par, ll total){
    for(auto &chd:adj[cur]){
        if(chd==par || done[chd]){
            continue;
        }
        if(sz[chd]>total/2){
            return get_cen(chd, cur, total);
        }
    }
    return cur;
}

void dfs(ll cur, ll par, ll dep, ll cen, ll lev){
    s2[cen].insert({dep, cur});
    dis2[cur][lev]=dep;
    boss2[cur][lev]=cen;
    for(auto &it:v[cur]){
        s[cen].insert({dep-d[it], it});
        // cout<<"inserting "<<cen<<' '<<dep-d[it]<<' '<<it<<'\n';
        dis[it][lev]=dep;
        boss[it][lev]=cen;
    }
    for(auto &chd:adj[cur]){
        if(chd==par || done[chd]) continue;
        dfs(chd, cur, dep+1, cen, lev);
    }
}

void cen_decomp(ll cur, ll lev){
    get_sz(cur, -1);
    ll cen=get_cen(cur, -1, sz[cur]);
    done[cen]=1;
    dfs(cen, -1, 0, cen, lev);
    for(auto &chd:adj[cen]){
        if(done[chd]){
            continue;
        }
        cen_decomp(chd, lev+1);
    }
}

void rem1(ll tar){
    for(ll i=0;i<LOG;i++){
        if(boss[tar][i]==-1) break;
        s[boss[tar][i]].erase({dis[tar][i]-d[tar], tar});
    }
}

ll f1(ll tar){
    for(ll i=LOG-1;i>=0;i--){
        if(boss[tar][i]==-1) continue;
        if(s2[boss[tar][i]].empty()) continue;
        pll tep=*s2[boss[tar][i]].begin();
        // cout<<"finding "<<tar<<' '<<i<<' '<<tep.F<<' '<<tep.S<<'\n';
        if(dis[tar][i]-d[tar]+tep.F<=0){
            return tep.S;
        }
    }
    return -1LL;
}

void rem2(ll tar){
    for(ll i=0;i<LOG;i++){
        if(boss2[tar][i]==-1) break;
        s2[boss2[tar][i]].erase({dis2[tar][i], tar});
    }
}

ll f2(ll tar){
    for(ll i=LOG-1;i>=0;i--){
        if(boss2[tar][i]==-1) continue;
        if(s[boss2[tar][i]].empty()) continue;
        pll tep=*s[boss2[tar][i]].begin();
        // cout<<"finding "<<tar<<' '<<i<<' '<<tep.F<<' '<<tep.S<<'\n';
        if(dis2[tar][i]+tep.F<=0){
            return tep.S;
        }
    }
    return -1LL;
}

vector<long long> find_spread(int N, int M, vector<int> A, vector<int> B, vector<int> P, vector<int> D, vector<int> C) { 
    memset(boss, -1, sizeof(boss));
    memset(boss2, -1, sizeof(boss2));
    memset(ans, -1, sizeof(ans));
    memset(dumb, 0, sizeof(dumb));
    memset(done, 0, sizeof(done));
    n=(ll) N;
    m=(ll) M;
    for(ll i=0;i<n-1;i++){
        adj[A[i]].pb(B[i]);
        adj[B[i]].pb(A[i]);
    }
    for(ll i=0;i<m;i++){
        p[i]=P[i];
        d[i]=D[i];
    }
    for(ll i=0;i<n;i++){
        c[i]=C[i];
    }
    for(ll i=0;i<m;i++){
        v[p[i]].pb(i);
    }
    cen_decomp(0, 0);
    // for(ll i=0;i<n;i++){
    //     for(ll j=0;j<LOG;j++){
    //         if(boss[i][j]!=-1){
    //             cout<<"boss: "<<i<<' '<<j<<' '<<boss[i][j]<<'\n';
    //         }
    //     }
    // }
    ans[0]=0;
    while(true){
        ll re=f1(0);
        if(re==-1) break;
        ll time=c[re];
        pq.push({time, re});
        rem2(re);
    }
    rem1(0);
    // cout<<f(0)<<'\n';
    while(!pq.empty()){
        pll cur=pq.top(); pq.pop();
        ll time=cur.F; 
        ll u=cur.S;
        if(dumb[u]) continue;
        dumb[u]=1;
        cout<<"found "<<time<<' '<<u<<'\n';
        // cout<<u<<' '<<time<<'\n';
        while(true){
            ll nxt=f2(u);
            if(nxt==-1) break;
            if(ans[nxt]!=-1) assert(false);
            ans[nxt]=time;
            while(true){
                ll re=f1(nxt);
                if(re==-1) break;
                // cout<<"from "<<nxt<<' '<<re<<'\n';
                ll time2=c[re]+ans[nxt];
                pq.push({time2, re});
                rem2(re); 
            }
            // pq.push({ans[nxt]+c[nxt], nxt});
            rem1(nxt);
        }
    }
    vll o(m);
    for(ll i=0;i<m;i++){
        o[i]=ans[i];
    }
    return o;
}