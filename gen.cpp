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
    ll n=5;
    cout<<n<<'\n';
    for(ll i=0;i<n-1;i++){
        ll cur=rand(0, 1);
        cout<<cur<<' ';
    }
    cout<<'\n';
    for(ll i=0;i<n-1;i++){
        ll cur=rand(0, 1);
        cout<<cur<<' ';
    }
    cout<<'\n';
    ll q=3;
    cout<<q<<'\n';
    for(ll i=0;i<q;i++){
        ll c=rand(0, n-1);
        ll d=rand(0, n-1);
        ll e=rand(0, n-1);
        ll f=rand(0, n-1);
        while(c==e && d==f){
            e=rand(0, n-1);
            f=rand(0, n-1);
        }
        cout<<c<<' '<<d<<' '<<e<<' '<<f<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  // int t=1;

  // cout<<t<<'\n';

  solve();

  return 0;
}