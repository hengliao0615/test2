#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

void solve(){
    ll n, m;
    cin>>n>>m;
    vector<array<ll, 3>> v(n);
    for(ll i=n-1;i>=0;i--){
        cin>>v[i][0]>>v[i][1]>>v[i][2];
    }
    vector<bool> done(m);
    vll a(m);
    ll ans=0;
    for(ll i=0;i<m;i++){
        cin>>a[i];
    }
    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            if(done[j]) continue;
            if(a[j]>=v[i][0] && a[j]<=v[i][1]){
                ans+=v[i][2];
                done[j]=1;
                break;
            }
        }
    }
    cout<<ans<<'\n';
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}