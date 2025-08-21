#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve(){

    ll n;
    cin>>n;
    vector<pll> a(n);

    for(auto &[x, y]:a){
        cin>>x>>y;
    }

    sort(a.begin(), a.end());

    ll siz=100, s=1000;

    cout<<siz<<'\n';

    for(ll i=s;i<s+siz;i++){
        cout<<a[i].F<<' '<<a[i].S<<'\n';
    }


}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}