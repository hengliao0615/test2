#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

ll rand(ll a, ll b){
    return a+rng()%(b-a+1);
}

void solve(){
    ll n=rand(1, 100);
    cout<<n<<'\n';
    for(ll i=0;i<n;i++){
        cout<<rand(1, 100)<<' ';
    }
    cout<<'\n';
    for(ll i=0;i<n;i++){
        cout<<rand(1, 100)<<' ';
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