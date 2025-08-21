#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

typedef long long ll;

ll rand(ll a, ll b){
    return a+rng()%(b-a+1);
}


void solve(){
    ll n=1000, k=2;
    cout<<n<<' '<<k<<'\n';
    for(ll i=0;i<2;i++){
        ll x=rand(1, 5);
        ll y=rand(1, 5);
        for(ll j=0;j<n/2;j++){
            while(true){
                ll xx=rand(1, 5);
                ll yy=rand(1, 5);
                ll xx2=rand(1, 5);
                ll yy2=rand(1, 5);
                if(xx<=x && yy<=y && xx2>=x && yy2>=y){
                    cout<<xx<<' '<<yy<<' '<<xx2<<' '<<yy2<<'\n';
                    break;
                }
            }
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