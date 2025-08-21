#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=165;

ll l, n, t;
ll x[mxN], y[mxN];
bool good[4][(1LL<<10)];
ll xx[4], yy[4];
bool dp[(1LL<<10)];
bool new_dp[(1LL<<10)];

void solve(){
    cin>>l>>n>>t;
    for(ll i=0;i<n;i++){
        cin>>x[i]>>y[i];
    }
    xx[0]=1;
    yy[0]=1;
    xx[1]=1;
    yy[1]=l;
    xx[2]=l;
    yy[2]=1;
    xx[3]=l;
    yy[3]=l;
    for(ll i=0;i<4;i++){
        for(ll mask=0;mask<(1LL<<n);mask++){
            ll cur=0;
            for(ll j=0;j<n;j++){
                if(((mask>>j)&1)==1){
                    cur+=2*(abs(xx[i]-x[j])+abs(yy[i]-y[j]));
                }
            }
            if(cur<=t){
                good[i][mask]=1;
            }
            else{
                good[i][mask]=0;
            }
        }
    }
    memset(dp, 0, sizeof(dp));
    dp[0]=1;
    for(ll i=0;i<4;i++){
        memset(new_dp, 0, sizeof(new_dp));
        for(ll pre=0;pre<(1LL<<n);pre++){
            if(!dp[pre]) continue;
            for(ll nxt=0;nxt<(1LL<<n);nxt++){
                if(!good[i][nxt]) continue;
                new_dp[pre|nxt]=1;
            }
        }
        for(ll mask=0;mask<(1LL<<n);mask++){
            dp[mask]=new_dp[mask];
        }
    }
    if(dp[(1LL<<n)-1]){
        cout<<"Yes\n";
    }
    else{
        cout<<"No\n";
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}