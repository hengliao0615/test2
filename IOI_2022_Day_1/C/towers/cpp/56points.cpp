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
}

int max_towers(int L, int R, int D) {
    if(!done){
        done=1;
        vector<pll> stk;
        for(ll i=0;i<n;i++){
            if(stk.empty()){
                lef[i]=-inf;
            }
            else{
                if(stk[0].F+D>h[i]) lef[i]=-inf;
                else{
                    ll tep=lower_bound(stk.begin(), stk.end(), make_pair(h[i]-D+1, -1LL))-stk.begin();
                    // ll tep=0;
                    tep--;
                    lef[i]=stk[tep].S;
                }
            }
            while(!stk.empty() && stk.back().F>=h[i]){
                stk.pop_back();
            }
            stk.pb({h[i], i});
        }
        stk.clear();
        for(ll i=n-1;i>=0;i--){
            if(stk.empty()){
                rig[i]=inf;
            }
            else{
                if(stk[0].F+D>h[i]) rig[i]=inf;
                else{
                    ll tep=lower_bound(stk.begin(), stk.end(), make_pair(h[i]-D+1, -1LL))-stk.begin();
                    // ll tep=0;
                    tep--;
                    rig[i]=stk[tep].S;
                }
            }
            while(!stk.empty() && stk.back().F>=h[i]){
                stk.pop_back();
            }
            stk.pb({h[i], i});
        }
        for(ll i=0;i<n;i++){
            a[i]=-inf;
            pre[i]=-inf;
        }
        for(ll i=0;i<n;i++){
            if(rig[i]!=inf){
                a[rig[i]]=max(a[rig[i]], lef[i]);
            }
        }
        pre[0]=a[0];
        for(ll i=1;i<n;i++){
            pre[i]=max(pre[i-1], a[i]);
        }

        vector<pll> v;

        for(ll i=0;i<n;i++){
            v.pb({a[i], i});
        }

        

        sort(v.begin(), v.end(), compare);

        ll pt=0;
        ll mn=n;
        up[n][0]=n;
        for(ll i=n-1;i>=0;i--){
            while(pt<(ll) v.size() && v[pt].F>=i){
                mn=min(mn, v[pt].S);
                pt++;
            }
            up[i][0]=mn;
        }

        for(ll j=1;j<LOG;j++){
            for(ll i=0;i<=n;i++){
                up[i][j]=up[up[i][j-1]][j-1];
            }
        }
    }
    if(R-L+1<3){
        return 1;
    }
    ll l=L, r=R;
    ll good=-1;
    while(l<=r){
        ll mid=(l+r)/2;
        if(pre[mid]>=L){
            good=mid;
            r=mid-1;
        }
        else{
            l=mid+1;
        }
    }
    if(good==-1) return 1;
    ll cur=good;
    ll cnt=1;
    for(ll i=LOG-1;i>=0;i--){
        if(up[cur][i]<=R){
            cnt+=(1LL<<i);
            cur=up[cur][i];
        }
    }
    return (int) cnt+1;
}
