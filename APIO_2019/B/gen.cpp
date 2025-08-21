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
  ll n=50000;
  ll m=100000;
  cout<<n<<' '<<m<<'\n';
  for(ll i=0;i<m;i++){
    ll u=rand(1, n-1);
    ll v=rand(u+1, n);
    ll w=rand(1, 1e9);
    cout<<u<<' '<<v<<' '<<w<<'\n'; 
  }
  ll q=100000;
  cout<<q<<'\n';
  for(ll i=0;i<q;i++){
    ll flag=rand(1, 2);
    cout<<flag<<' ';
    if(flag==1){
        cout<<rand(1, m)<<' '<<rand(1, 1e9)<<'\n';
    }
    else{
        cout<<rand(1, n)<<' '<<rand(1, 1e9)<<'\n';
    }
    }

}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}