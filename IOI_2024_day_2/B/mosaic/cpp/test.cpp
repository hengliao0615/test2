#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

void solve(){
    ll n;
    cin>>n;
    vector<vll> a(n, vll(n));
    for(ll i=0;i<n;i++){
        cin>>a[0][i];
    }
    for(ll i=0;i<n;i++){
        cin>>a[i][0];
    }
    for(ll i=1;i<n;i++){
        for(ll j=1;j<n;j++){
            if(a[i-1][j]==0 && a[i][j-1]==0) a[i][j]=1;
        }
    }
    cout<<"result:\n";
    for(ll i=0;i<n;i++){
        for(ll j=0;j<n;j++){
            cout<<a[i][j]<<' ';
        }
        cout<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}