#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef unsigned long long ll;
typedef unsigned __int128 i128;

ll a, b, mod;
map<ll, ll> mp;

ll f(ll tar){
    if(tar==1) return a;
    if(mp.find(tar)!=mp.end()) return mp[tar];
    if(tar%2==1){
        ll re=f(tar/2);
        ll re2=f(tar/2+1);
        i128 tep=((i128) re*re2)%mod;
        tep+=mod-a;
        // if(tep<0) tep+=mod;
        tep%=mod;
        mp[tar]=(ll) tep;
        return mp[tar];
    }
    else{
        ll re=f(tar/2);
        i128 tep=((i128) re*re)%mod;
        tep+=mod-2;
        tep%=mod;
        mp[tar]=(ll) tep;
        return mp[tar];
    }
}

void solve(){
    cin>>a>>b>>mod;
    a%=mod;
    cout<<f(b)<<'\n';
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}