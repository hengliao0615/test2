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

array<int, 2> roadwork(string s){
    ll n=((ll) s.length()+2)/2;
    vector<bool> a(n);
    vector<bool> b(n);
    ll pt1=0, pt2=0;
    ll ans=0;
    char pre='$';
    ll cnt=0;
    vector<pair<char, ll>> v;
    for(ll i=0;i<(ll) s.length();i++){
        if(s[i]==pre) cnt++;
        else{
            if(cnt>0) v.pb({pre, cnt});
            cnt=1;
        } 
        pre=s[i];
    }
    v.pb({pre, cnt});
    for(auto &[x, y]:v){
        if(x=='A'){
            // if(a[pt1]) continue;
            if((!a[pt1]) && (!b[pt2])){
                a[pt1]=1;
                ans++;
                ans2*=y;
                ans2%=mod;
                for(ll i=0;i<y;i++){
                    pt2++;
                }
            }
            if(y==1){
                pt2++;
                if((!a[pt1]) && (!b[pt2])){
                    a[pt1]=1;
                    b[pt2]=1;
                    ans++;
                }
            }
            else{
                if(!a[pt1]){
                    a[pt1]=1;
                    ans++;
                    ans2*=y-1;
                    ans2%=mod;
                }
                for(ll i=0;i<y;i++){
                    pt2++;
                }
            }
        }
        else{
            if(y==1){
                pt1++;
                if((!a[pt1]) && (!b[pt2])){
                    a[pt1]=1;
                    b[pt2]=1;
                    ans++;
                }
            }
            else{
                if(!b[pt2]){
                    b[pt2]=1;
                    ans++;
                    ans2*=y-1;
                    ans2%=mod;
                }
                for(ll i=0;i<y;i++){
                    pt1++;
                }
            }
        }
    }
    return {(int) ans, (int) ans2};
}
