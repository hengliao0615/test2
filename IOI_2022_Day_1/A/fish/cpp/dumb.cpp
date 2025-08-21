#include "fish.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

namespace{
    const ll mxN=6e5+5; // warning
    const ll inf=1e18;

    ll dp[mxN][2];
    ll dp2[mxN];
    ll mxdp2[mxN];
    ll a[mxN];
    vll pre[mxN];
    vll v[mxN];
    vll v2[mxN];
    vll v3[mxN];

    vector<pll> con;

    ll id(pll tar){
        return lower_bound(con.begin(), con.end(), tar)-con.begin();
    }

    bool check(pll tar){
        ll tep=id(tar);
        if(tep>=con.size()) return false;
        if(con[tep].F!=tar.F || con[tep].S!=tar.S){
            return false;
        }
    }

    ll id2(ll tar, ll idx){
        return lower_bound(v[idx].begin(), v[idx].end(), tar)-v[idx].begin();
    }

    ll id3(ll tar, ll idx){
        return lower_bound(v2[idx].begin(), v2[idx].end(), tar)-v2[idx].begin();
    }

    ll id4(ll tar, ll idx){
        return lower_bound(v3[idx].begin(), v3[idx].end(), tar)-v3[idx].begin();
    }
    ll ans;
}

long long max_weights(int n, int m, vector<int> X, vector<int> Y,
                      vector<int> W) {
    memset(a, 0, sizeof(a));
    memset(dp, 0, sizeof(dp));
    memset(dp2, 0, sizeof(dp2));
    memset(mxdp2, 0, sizeof(mxdp2));
    for(ll i=0;i<m;i++){
        con.pb({X[i], Y[i]});
        con.pb({X[i], Y[i]-1});
        con.pb({X[i], Y[i]+1});
        v[X[i]].pb(Y[i]);
        v2[X[i]].pb(Y[i]+1);
        v3[X[i]].pb(Y[i]);
        v3[X[i]].pb(Y[i]-1);
        v3[X[i]].pb(Y[i]+1);
    }
    
    for(ll i=0;i<n;i++){
        v[i].pb(n);
        v2[i].pb(0);
        v3[i].pb(0);
        v3[i].pb(n);
        v3[i].pb(n-1);
        v3[i].pb(1);
        con.pb({i, n});
        con.pb({i, 0});
        sort(v[i].begin(), v[i].end());
        v[i].erase(unique(v[i].begin(), v[i].end()), v[i].end());
        sort(v2[i].begin(), v2[i].end());
        v2[i].erase(unique(v2[i].begin(), v2[i].end()), v2[i].end());
        sort(v3[i].begin(), v3[i].end());
        v3[i].erase(unique(v3[i].begin(), v3[i].end()), v3[i].end());
    }
    sort(con.begin(), con.end());
    con.erase(unique(con.begin(), con.end()), con.end());
    for(ll i=0;i<m;i++){
        a[id({X[i], Y[i]})]=W[i];
    }
    for(ll i=0;i<n;i++){
        ll p=0;
        for(auto &it:v3[i]){
            ll cur=p;
            if(check({i, it})){
                cur+=a[id({i, it})];
            }
            pre[i].pb(cur);
            p=cur;
        }
    }
    ans=0;

    for(ll i=1;i<n;i++){
        for(ll k=0;k<2;k++){
            if(k==0){
                ll mx=-inf;
                ll pt=0;
                for(auto &it:v[i]){
                    while(pt<v[i-1].size() && v[i-1][pt]<=it){
                        mx=max(mx, dp[id({i-1, v[i-1][pt]})][0]-pre[i-1][id4(v[i-1][pt], i-1)]);
                        pt++;
                    }
                    ll val=mx;
                    if(pt>0){
                        val+=pre[i-1][id4(v[i-1][pt-1], i-1)];
                    }
                    dp[id({i, it})][k]=max(dp[id({i, it})][k], val);
                }
                mx=-inf;
                pt=0;
                ll pt2=0;
                for(auto &it:v[i]){
                    // mx=max(mx, dp2[i-1][j-1]-pre[i-1][j-1]);
                    while(pt<v2[i-1].size() && v2[i-1][pt]<=it-1){
                        mx=max(mx, dp2[id({i-1, v2[i-1][pt]})]-pre2[i-1][id3(v2[i-1][pt], i-1)]);
                        pt++;
                    }
                    while(pt2<v[i-1].size() && v[i-1][pt2]<=it){
                        // mx=max(mx, dp[id({i-1, v[i-1][pt]})][0]-pre[i-1][id2(v[i-1][pt], i-1)]);
                        pt2++;
                    }
                    ll val=mx;
                    if(pt2>0){
                        val+=pre[i-1][id2(v[i-1][pt2-1], i-1)];
                    }
                    dp[id({i, it})][k]=max(dp[id({i, it})][k], val);
                    dp[id({i, it})][k]=max(dp[id({i, it})][k], mxdp2[i-1]);
                }
            }
            else{
                ll mx=-inf;
                ll pt=(ll) v[i-1].size()-1;
                for(ll j=(ll) v[i].size()-1;j>=0;j--){
                    ll it=v[i][j];
                    while(pt>=0 && v[i-1][pt]>=it){
                        mx=max(mx, dp[id({i-1, v[i-1][pt]})][0]+pre[i][id2(v[i-1][pt], i)]);
                        mx=max(mx, dp[id({i-1, v[i-1][pt]})][1]+pre[i][id2(v[i-1][pt], i)]);
                        pt--;
                    }
                    dp[i][j][k]=max(dp[i][j][k], mx-pre[i][j]);
                }
            }
            for(auto &it:v[i]){
                ans=max(ans, dp[id(i, it)][k]);
            }
        }
        // for(ll t=0;t<=n;t++){
        dp2[id(i, 0)]=max(dp2[id(i, 0)], mxdp2[i-1]);
        // }
        for(auto &it:v2[i]){
            dp2[{i, it}]=max(dp2[{i, it}], dp[i-1][j][0]+pre[i][j]);
            dp2[i][j]=max(dp2[i][j], dp[i-1][j][1]+pre[i][j]);
            mxdp2[i]=max(mxdp2[i], dp2[i][j]);
            ans=max(ans, dp2[i][j]);
        }
    }
    return ans;
}   
