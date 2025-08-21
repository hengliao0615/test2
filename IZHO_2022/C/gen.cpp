#pragma GCC optimize("O3,Ofast")
#include<bits/stdc++.h>
#include<chrono>
#include<random>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

typedef long long ll;

const ll mxN=1e9;

void solve(){
    cout<<1<<'\n';
    ll n=5e4;
    cout<<n<<' '<<2<<'\n';
    for(ll i=0;i<n;i++){
        cout<<rng()%mxN+1<<' ';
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