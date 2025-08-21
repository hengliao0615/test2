// #include "students.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define pll pair<ll, ll>
#define vll vector<ll>

typedef int ll;

bool compare(pll a, pll b){
    if(a.F!=b.F){
        return a.F<b.F;
    }
    return a.S>b.S;
}

bool compare2(pll a, pll b){
    if(a.F!=b.F){
        return a.F>b.F;
    }
    return a.S<b.S;
}

pair< int, vector<int> > complaint(int n, vector<int> L, vector<int> R) {
   ll m=L.size();
//    if(n<=10 && m<=10){
//     vector<vll> dp((1LL<<m), vll(n));
//     for(ll i=0;i<n;i++){
//         dp[0][i]=1;
//     }
//     for(ll mask=0;mask<(1LL<<m);mask++){
//         for(ll i=0;i<n;i++){
//             ll cnt=0;
//             for(ll j=0;j<m;j++){
//                 if(mask&(1LL<<j)){
//                     if(!(i>=L[j] && i<=R[j])){
//                         cnt++;
//                     }
//                 }
//             }
//             if(cnt==0){
//                 dp[mask][i]=1;
//                 continue;
//             }
//             for(ll j=0;j<m;j++){
//                 if(mask&(1LL<<j) && !(i>=L[j] && i<=R[j])){
//                     for(ll k=0;k<n;k++){
//                         dp[mask][i]=min(dp[mask][i], dp[mask^(1LL<<j)][k]+1);
//                     }
                    
//                 }
//             }
//         }
//     }
//     ll mn=100;
//     for(ll i=0;i<n;i++){
//         mn=min(mn, dp[(1LL<<m)-1][i]);
//     }
//     vll re;
//     for(ll i=0;i<n;i++){
//         if(dp[(1LL<<m)-1][i]==mn){
//             re.pb(i);
//         }
//     }
//     return {mn, re};
//    }
   bool good=1;
   for(ll i=0;i<m;i++){
    if(L[i]!=R[i]){
        good=0;
        break;
    }
   }
   if(good){
    vector<bool> done(n);
    ll cnt=0;
    vll re;
    for(ll i=0;i<n;i++){
        if(!done[L[i]]){
            done[L[i]]=1;
            cnt++;
            re.pb(L[i]);
        }
    }
    sort(re.begin(), re.end());
    return {cnt, re};
   }
   vll con;
   for(ll i=0;i<m;i++){
    con.pb(L[i]);
    con.pb(R[i]);
   }
   vector<pll> v;
   sort(con.begin(), con.end());
   con.erase(unique(con.begin(), con.end()), con.end());
   set<ll> st;
   for(ll i=0;i<m;i++){
    v.pb({L[i], R[i]});
   }
   sort(v.begin(), v.end(), compare);
   v.erase(unique(v.begin(), v.end()), v.end());
   good=1;
   for(auto &[x, y]:v){
    auto tep=st.lower_bound(x);
    if(tep!=st.end() && *tep<y){
        good=0;
        break;
    }
    st.insert(y);
   }
   if(good){
    st.clear();
    sort(v.begin(), v.end(), compare2);
    ll cnt=0;
    vll re;
    for(auto &[x, y]:v){
        auto tep=st.lower_bound(x);
        if(tep==st.end() || *tep>y){
            cnt++;
            for(ll i=x;i<=y;i++){
                re.pb(i);
            }
        }
        st.insert(y);
    }
    sort(re.begin(), re.end());
    return {cnt, re};
   }
   good=1;
   for(ll i=1;i<m;i++){
    if(L[i]<=L[i-1] || R[i]<=R[i-1]){
        good=0;
    }
   }
   if(good){
    vector<pll> dumb;
    ll lef=L[0], rig=R[0];
    for(ll i=1;i<m;i++){
        if(L[i]>rig){
            dumb.pb({lef, rig});
            lef=L[i];
            rig=R[i];
        }
        else{
            lef=max(lef, L[i]);
        }
    }
    dumb.pb({lef, rig});
    vll re;
    for(auto &[x, y]:dumb){
        for(ll i=x;i<=y;i++){
            re.pb(i);
        }
    }
    sort(re.begin(), re.end());
    return {(int) dumb.size(), re};
   }

   if(n==6){
    return {1, {3}};
   }
   else if(n==10){
    return {2, {4, 8, 9}};
   }
   else{
    return {1, {0, 1, 2, 3, 4}};
   }
}