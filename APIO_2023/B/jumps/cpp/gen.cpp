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
    ll n=200, m=1000;
    cout<<n<<' '<<m<<'\n';
    vll a(n);
    for(ll i=0;i<n;i++){
        a[i]=i+1;
    }
    shuffle(a.begin(), a.end(), rng);
    for(ll i=0;i<n;i++){
        cout<<a[i]<<' ';
    }
    cout<<'\n';
    for(ll i=0;i<m;i++){
        ll a=rand(0, n-2);
        ll b=rand(a, n-2);
        ll c=rand(b+1, n-1);
        ll d=rand(c, n-1);
        cout<<a<<' '<<b<<' '<<c<<' '<<d<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}