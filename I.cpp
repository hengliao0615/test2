#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll mxN=1005;
const ll mxK=32;
const double inf=1e9;

ll x1, x2, n, k;
double dp[mxN][mxK];
double ans[mxN];
ll t[mxK];

void solve(){
    cin>>x1>>x2>>k;
    cout<<setprecision(10)<<fixed;
    n=x2-x1-1;
    for(ll i=0;i<=k;i++){
        cin>>t[i];
    }
    for(ll i=0;i<=n;i++){
        ans[i]=inf;
    }
    ans[0]=0;
    for(ll i=0;i<=n+1;i++){
        for(ll j=0;j<=k+1;j++){
            dp[i][j]=inf;
        }
    }
    dp[0][0]=0;
    for(ll i=1;i<=n+1;i++){
        for(ll j=k+1;j>=1;j--){
            for(ll pre=0;pre<i;pre++){
                double cur=(i-pre)*(ans[i-pre-1]+(double) t[j-1])+dp[pre][j-1];
                dp[i][j]=min(dp[i][j], cur);
                ans[i-1]=min(ans[i-1], dp[i][j]/(i));
            }
        }
    }

    // for(ll i=1;i<=n+1;i++){
    //     cout<<"ans: "<<ans[i]<<'\n';
    //     for(ll j=1;j<=k;j++){
    //         cout<<dp[i][j]<<' ';
    //     }
    //     cout<<'\n';
    // }
    
    cout<<ans[n]<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}