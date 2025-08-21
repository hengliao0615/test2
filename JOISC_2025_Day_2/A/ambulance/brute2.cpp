#pragma GCC optimize("Ofast")
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

const ll mxN=165;

ll l, n, t;
ll x[mxN], y[mxN];
ll xx[4], yy[4];
ll dp[mxN][mxN][mxN];
ll new_dp[mxN][mxN][mxN];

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
    memset(dp, -1, sizeof(dp));
    dp[t][t][t]=t;
    for(ll i=0;i<n;i++){
        memset(new_dp, -1, sizeof(new_dp));
        for(ll j=0;j<=t;j++){
            for(ll k=0;k<=t;k++){
                for(ll ii=0;ii<=t;ii++){
                    if(dp[j][k][ii]==-1) continue;
                    for(ll p=0;p<4;p++){
                        ll cur=2*(abs(xx[p]-x[i])+abs(yy[p]-y[i]));
                        if(p==0){
                            if(cur<=j){
                                new_dp[j-cur][k][ii]=max(new_dp[j-cur][k][ii], dp[j][k][ii]);
                            }
                        }
                        else if(p==1){
                            if(cur<=k){
                                new_dp[j][k-cur][ii]=max(new_dp[j][k-cur][ii], dp[j][k][ii]);
                            }
                        }
                        else if(p==2){
                            if(cur<=ii){
                                new_dp[j][k][ii-cur]=max(new_dp[j][k][ii-cur], dp[j][k][ii]);
                            }
                        }
                        else{
                            if(cur<=dp[j][k][ii]){
                                new_dp[j][k][ii]=max(new_dp[j][k][ii], dp[j][k][ii]-cur);
                            }
                        }
                    }
                }
            }
        }
        for(ll j=0;j<=t;j++){
            for(ll k=0;k<=t;k++){
                for(ll ii=0;ii<=t;ii++){
                    dp[j][k][ii]=new_dp[j][k][ii];
                }
            }
        }
    }
    bool ans=0;
    for(ll i=0;i<=t;i++){
        for(ll j=0;j<=t;j++){
            for(ll k=0;k<=t;k++){
                if(dp[i][j][k]>=0){
                    ans=1;
                }
            }
        }
    }
    if(ans){
        cout<<"Yes\n";
    }
    else{
        cout<<"No\n";
    }
    /*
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
        */
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}