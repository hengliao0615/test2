#include<bits/stdc++.h>
#include "maxsum.h"
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;
const ll inf=1e18; 
const ll LOG=21;

vector<long long> maxsum(
    vector<int> a, vector<int> b, 
    vector<int> L1, vector<int> R1, 
    vector<int> L2, vector<int> R2){

    ll n=a.size();

    vll pre(n);
    vll premx(n);
    pre[0]=(ll) a[0];
    premx[0]=pre[0];
    for(ll i=1;i<n;i++){
        pre[i]=max(pre[i-1]+(ll) a[i], (ll) a[i]);
        premx[i]=max(premx[i-1], pre[i]);
    }

    vll suf(n);
    vll sufmx(n);
    suf[n-1]=(ll) a[n-1];
    sufmx[n-1]=suf[n-1];
    for(ll i=n-2;i>=0;i--){
        suf[i]=max(suf[i+1]+(ll) a[i], (ll) a[i]);
        sufmx[i]=max(sufmx[i+1], suf[i]);
    }

    vector<ll> dp(n);
    dp[0]=(ll) b[0];
    for(ll i=1;i<n;i++){
        dp[i]=dp[i-1]+(ll) b[i];
    }

    vector<array<ll, LOG>> rmq(n);
    vector<array<ll, LOG>> rmq2(n);

    for(ll i=0;i<n;i++){
        rmq[i][0]=dp[i];
    }
    for(ll j=1;j<LOG;j++){
        for(ll i=0;i+(1LL<<j)-1<n;i++){
            rmq[i][j]=max(rmq[i][j-1], rmq[i+(1LL<<(j-1))][j-1]);
        }
    }

    for(ll i=0;i<n;i++){
        rmq2[i][0]=dp[i];
    }
    for(ll j=1;j<LOG;j++){
        for(ll i=0;i+(1LL<<j)-1<n;i++){
            rmq2[i][j]=min(rmq2[i][j-1], rmq2[i+(1LL<<(j-1))][j-1]);
        }
    }

    auto getmax=[&](ll lef, ll rig){
        ll diff=rig-lef+1;
        ll lg=31-__builtin_clz(diff);
        ll re=max(rmq[lef][lg], rmq[rig-(1LL<<lg)+1][lg]);
        return re;
    };

    auto getmin=[&](ll lef, ll rig){
        ll diff=rig-lef+1;
        ll lg=31-__builtin_clz(diff);
        ll re=min(rmq2[lef][lg], rmq2[rig-(1LL<<lg)+1][lg]);
        return re;
    };

    auto qry=[&](ll lef, ll rig){
        if(rig<lef) return false;
        // cout<<"qrying "<<lef<<' '<<rig<<'\n';
        if(lef>0 && pre[lef-1]>0){
            // cout<<"one\n";
            return false;
        }
        if(rig<n-1 && suf[rig+1]>0){
            // cout<<"two\n";
            return false;
        }
        ll sum=dp[rig];
        if(lef>0){
            sum-=dp[lef-1];
        }
        if(lef>0 && premx[lef-1]>sum){
            // cout<<"three\n";
            return false;
        }  
        if(rig<n-1 && sufmx[rig+1]>sum){
            // cout<<"four\n";
            return false;
        }
        if(getmax(lef, rig)>dp[rig]){
            // cout<<"five\n";
            return false;
        }
        ll t1=lef, t2=rig;
        if(t1>0) t1--;
        t2--;
        if(t2<0) return true;
        if(lef==0){
            if(getmin(t1, t2)<0){
                // cout<<"six\n";
                return false;
            }
        }
        else{
            if(getmin(t1, t2)<dp[lef-1]){
                // cout<<"seven\n";
                return false;
            }
        }
        return true;
    };  

    ll q=L1.size();
    vll re(q);

    if(n<=5000){
        vector<vll> good(n, vll(n));
        for(ll i=0;i<n;i++){
            for(ll j=i;j<n;j++){
                good[i][j]=(ll) qry(i, j);
                // if(qry(i, j)) cout<<"good : "<<i<<' '<<j<<'\n';
            }
        }
        vector<vll> pre2(n+1, vll(n+1));
        for(ll i=0;i<n;i++){
            for(ll j=0;j<n;j++){
                pre2[i+1][j+1]=pre2[i+1][j]+pre2[i][j+1]-pre2[i][j]+good[i][j];
            }
        }
        for(ll i=0;i<q;i++){
            L1[i]++; R1[i]++; L2[i]++; R2[i]++;
            re[i]=pre2[R1[i]][R2[i]]-pre2[R1[i]][L2[i]-1]-pre2[L1[i]-1][R2[i]]+pre2[L1[i]-1][L2[i]-1];
        }
    }
    else{
        for(ll i=0;i<q;i++){
            if(qry(L1[i], L2[i])){
                re[i]=1;
            }
        }
    }
    
    
    return re;
    /*
    ll sum=0;
    ll in=0;
    ll inmx=-inf;
    for(ll i=L1[0];i<=L2[0];i++){
        ll cur=max((ll) b[i], (ll) b[i]+in);
        inmx=max(inmx, cur);
        in=cur;
        sum+=(ll) b[i];
    }
    if(sum==in && inmx==in && pre<=0 && suf<=0 && premx<=sum && sufmx<=sum){
        return {1};
    }
    else{
        return {0};
    }
        */
}