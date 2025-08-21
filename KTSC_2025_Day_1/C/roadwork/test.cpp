// #include "roadwork.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mod=1e9+7;

ll dp[2][2];
ll new_dp[2][2];

array<int, 2> roadwork(string s){
    ll n=((ll) s.length()+2)/2;
    vector<bool> a(n);
    vector<bool> b(n);
    ll pt1=0, pt2=0;
    vll ans((ll) s.length()+1);
    a[0]=1;
    b[0]=1;
    ans[0]=1;
    for(ll i=0;i<(ll) s.length();i++){
        ans[i+1]=ans[i];
        if(s[i]=='A'){
            pt2++;
        }
        else{
            pt1++;
        }
        if((!a[pt1]) && (!b[pt2])){
            a[pt1]=1;
            b[pt2]=1;
            ans[i+1]++;
        }
    }
    dp[0][0]=0;
    dp[0][1]=1;
    dp[1][0]=1;
    dp[1][1]=0;
    pt1=0; pt2=0;
    for(ll i=0;i<(ll) s.length()-1;i++){
        if(ans[i]==ans[i+1]){
            if(s[i]=='A'){
                if(s[i+1]=='A'){
                    new_dp[0][0]=dp[0][0];
                    new_dp[0][1]=(dp[0][1]+dp[1][0])%mod;
                    new_dp[1][0]=dp[1][0];
                    new_dp[1][1]=dp[1][1];
                }
                else{
                    new_dp[0][0]=0;
                    new_dp[0][1]=dp[1][0];
                    new_dp[1][0]=(dp[1][0]+dp[0][0])%mod;
                    new_dp[1][1]=(dp[1][1]+dp[0][1])%mod;
                }
            }
            else{
                if(s[i+1]=='A'){
                    new_dp[0][0]=0;
                    new_dp[0][1]=dp[1][0];
                    new_dp[1][0]=(dp[1][0]+dp[0][0])%mod;
                    new_dp[1][1]=(dp[1][1]+dp[0][1])%mod;
                }
                else{
                    new_dp[0][0]=dp[0][0];
                    new_dp[0][1]=(dp[0][1]+dp[1][0])%mod;
                    new_dp[1][0]=dp[1][0];
                    new_dp[1][1]=dp[1][1];
                }
            }
        }
        else{
            assert(ans[i]+1==ans[i+1]);
            if(s[i]=='A'){
                if(s[i+1]=='A'){
                    new_dp[0][0]=(dp[0][1]+dp[1][0])%mod;
                    new_dp[0][1]=dp[1][1];
                    new_dp[1][0]=dp[1][1];
                    new_dp[1][1]=0;
                }
                else{
                    new_dp[0][0]=dp[1][0];
                    new_dp[0][1]=dp[1][1];
                    new_dp[1][0]=(dp[1][1]+dp[0][1])%mod;
                    new_dp[1][1]=0;
                }
            }
            else{
                if(s[i+1]=='A'){
                    new_dp[0][0]=dp[1][0];
                    new_dp[0][1]=dp[1][1];
                    new_dp[1][0]=(dp[1][1]+dp[0][1])%mod;
                    new_dp[1][1]=0;
                }
                else{
                    new_dp[0][0]=(dp[0][1]+dp[1][0])%mod;
                    new_dp[0][1]=dp[1][1];
                    new_dp[1][0]=dp[1][1];
                    new_dp[1][1]=0;
                }
            }
        }
        for(ll j=0;j<2;j++){
            for(ll k=0;k<2;k++){
                dp[j][k]=new_dp[j][k];
            }
        }
    }
    ll ans2=0;
    if(ans[(ll) s.length()-1]==ans[(ll) s.length()]){
        ans2=((dp[1][1]+dp[0][1]+dp[1][0])%mod);
    }
    else{
        ans2=dp[1][1];
    }
    return {(int) ans[(ll) s.length()], (int) ans2};
}