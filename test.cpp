#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll mxN=1e4+5;
const ll mod=1e9+7;

ll n;
ll r[mxN];
string s[mxN];
ll ans;

ll pw(ll a, ll b){
    ll re=1;
    a%=mod;
    for(ll i=0;i<63;i++){
        if(b&(1LL<<i)){
            re*=a;
            re%=mod;
        }
        a*=a;
        a%=mod;
    }
    return re;
}

ll inv(ll tar){
    return pw(tar, mod-2);
}

ll repstring(string a, ll b){
    ll len=a.length();
    ll teppw=pw(10, len);
    teppw-=1;
    if(teppw<0) teppw+=mod;
    ll tepval=pw(10, len*b);
    tepval-=1;
    if(tepval<0) tepval+=mod;
    ll co=tepval*inv(teppw);
    co%=mod;
    cout<<"teppw: "<<teppw<<'\n';
    cout<<"tepval: "<<tepval<<'\n';
    cout<<"co: "<<co<<'\n';
    ll val=0;
    for(ll i=0;i<len;i++){
        val*=10;
        val%=mod;
        val+=a[i]-'0';
        val%=mod;
    }
    return (co*val)%mod;
}

void solve(){
    string s;
    ll n;
    cin>>s>>n;
    cout<<repstring(s, n)<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}