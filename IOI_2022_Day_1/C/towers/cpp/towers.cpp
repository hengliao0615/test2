#include "towers.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

namespace{

    const ll mxN=1e5+5;
    const ll inf=1e18;
    const ll LOG=20;

    ll n;
    ll h[mxN];
    ll lef[mxN], rig[mxN];
    ll a[mxN];
    ll pre[mxN];
    ll up[mxN][LOG];
    ll mx, idx;
    bool done=0;

    bool compare(pll x, pll y){
        if(x.F!=y.F){
            return x.F>y.F;
        }
        return x.S<y.S;
    }
}

void init(int N, vector<int> H) {
    n=N;
    for(ll i=0;i<n;i++){
        h[i]=H[i];
    }
    mx=-inf;
    for(ll i=0;i<n;i++){
        if(h[i]>mx){
            mx=h[i];
            idx=i;
        }
    }
}

int max_towers(int L, int R, int D) {
    if(R-L+1<3){
        return 1;
    }
    if(idx<=L || idx>=R) return 1;
    if(mx-h[L]<D || mx-h[R]<D) return 1;
    return 2;
}
