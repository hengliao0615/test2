#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll mxN=2e5+5;

void solve(){
    ll n;
    cin>>n;
    vll a(n-1);
    for(auto &it:a){
        cin>>it;
    }
    vll b(n-1);
    for(auto &it:b){
        cin>>it;
    }

    ll q;
    cin>>q;
    while(q--){
        ll c, d, e, f;
        cin>>c>>d>>e>>f;
        ll ans=0;
        if(c>e){
            ans++;
        }
        if(d>f){
            ans++;
        }
        cout<<ans<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}