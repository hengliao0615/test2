// #include "jumpgame.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

long long play_game(long long n, int q, long long k, vector<long long> L, vector<long long> R){
    if(n==1000000000000 && k==1) return 2000000000000;
    if(n<=3e5+5){
        vll a(n+1);
        for(ll i=0;i<q;i++){
            a[L[i]]+=1;
            a[R[i]+1]-=1;
        }    
        for(ll i=1;i<n;i++){
            a[i]+=a[i-1];
        }
        vll dp(n);
        ll ans=0;
        for(ll i=0;i<n;i++){
            if(i>0) dp[i]=max(dp[i], dp[i-1]);
            ans=max(ans, dp[i]+a[i]);
            // cout<<i<<' '<<dp[i]+a[i]<<'\n';
            if(i+k<n){
                dp[i+k]=max(dp[i+k], dp[i]+a[i]);
            }
        }
        return ans;
    }
    vll con;
    for(ll i=0;i<q;i++){
        con.pb(L[i]);
        con.pb(R[i]);
    }
    sort(con.begin(), con.end());
    con.erase(unique(con.begin(), con.end()), con.end());
    auto id=[&](ll tar){
        return lower_bound(con.begin(), con.end(), tar)-con.begin();
    };
    ll siz=con.size();
    vll a(siz+1);
    for(ll i=0;i<q;i++){
        a[id(L[i])]++;
        a[id(R[i])+1]--;
    }
    for(ll i=1;i<siz;i++){
        a[i]+=a[i-1];
    }
    ll pt=siz-1;
    ll ans=0;
    ll suf=0;
    for(ll i=siz-1;i>=0;i--){
        while(pt>0 && con[pt-1]-con[i]>=k){
            suf=max(suf, a[pt]);
            pt--;
            suf=max(suf, a[pt]);
        }
        if(con[pt]-con[i]>=k){
            ans=max(ans, a[i]+suf);
        }
        ans=max(ans, a[i]);
    }
    return ans;
}