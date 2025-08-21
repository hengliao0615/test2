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
    return rng()%(b-a+1)+a;
}

void solve(){
    ll n;
    n=6;
    cout<<n<<'\n';
    ll f=rand(0, 1);
    cout<<f<<' ';
    for(ll i=1;i<n;i++){
        cout<<rand(0, 1)<<' ';
    }
    cout<<'\n';
    cout<<f<<' ';
    for(ll i=1;i<n;i++){
        cout<<rand(0, 1)<<' ';
    }
    cout<<'\n';
    cout<<1<<'\n';
    ll tep=rand(0, n-1);
    cout<<tep<<' '<<rand(tep, n-1)<<' ';
    tep=rand(0, n-1);
    cout<<tep<<' '<<rand(tep, n-1)<<'\n';
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}