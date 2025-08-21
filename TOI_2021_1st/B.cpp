#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll inf=1e10;
const ll mxN=505;


ll m, n, k, r;

ll dp[mxN][mxN];
ll new_dp[mxN][mxN];
ll pw[2*mxN];

ll add(ll a, ll b){
    if(a+b>=inf){
        return inf;
    }
    return a+b;
}

void solve(){
    memset(dp, 0, sizeof(dp));
    memset(new_dp, 0, sizeof(new_dp));
    cin>>m>>n>>k>>r;
    pw[0]=1;
    for(ll i=0;i<n+m;i++){
        pw[i]=pw[i-1]*2;
        pw[i]%=k;
    }
    dp[0][0]=1;
    for(ll i=0;i<n+m-1;i++){
        memset(new_dp, 0, sizeof(new_dp));
        for(ll j=0;j<=n;j++){
            for(ll rem=0;rem<k;rem++){
                new_dp[j][rem]=add(new_dp[j][rem], dp[j][rem]);
                if(j<n){
                    ll tep=rem+pw[i];
                    tep%=k;
                    new_dp[j+1][tep]=add(new_dp[j+1][tep], dp[j][rem]);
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