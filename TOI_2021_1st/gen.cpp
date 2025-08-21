#include<bits/stdc++.h>
#include<chrono>
#include<random>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

ll rnd(ll a, ll b){
    return rng()%(b-a+1)+a;
}

void solve(){
    ll n=rnd(10, 1000);
    ll m=rnd(10, 1000);
    cout<<n<<' '<<m<<'\n';
    for(ll i=0;i<n;i++){
        ll l=rnd(0, 1000);
        ll r=rnd(l, 1000);
        ll w=rnd(0, 1000);
        cout<<l<<' '<<r<<' '<<w<<'\n';
    }
    for(ll i=0;i<m;i++){
        cout<<rnd(0, 10000)<<' ';
    }
    cout<<'\n';
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}