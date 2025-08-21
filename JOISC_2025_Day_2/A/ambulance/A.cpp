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
const ll mxM=2e4+5;

ll l, n, t;
ll x[mxN], y[mxN];
ll xx[4], yy[4];
ll dp[mxM][mxN];
ll dp2[mxM][mxN];

void solve(){
    cin>>l>>n>>t;
    for(ll i=0;i<n;i++){
        cin>>x[i]>>y[i];
    }
    sort(x, x+n);
    xx[0]=1;
    yy[0]=1;
    xx[1]=1;
    yy[1]=l;
    xx[2]=l;
    yy[2]=1;
    xx[3]=l;
    yy[3]=l;
    memset(dp, -1, sizeof(dp));
    for(ll i=0;i<=t;i++){
        dp[i][0]=t;
    }
    for(ll i=0;i<n;i++){
        ll tep=2*(abs(xx[0]-x[i])+abs(yy[0]-y[i]));
        ll tep2=2*(abs(xx[1]-x[i])+abs(yy[1]-y[i]));
        for(ll j=0;j<=t;j++){
            if(dp[j][i]==-1) continue;
            if(tep<=dp[j][i]){
                dp[j][i+1]=max(dp[j][i+1], dp[j][i]-tep);
            }
            if(tep<=j){
                dp[j-tep][i+1]=max(dp[j-tep][i+1], dp[j][i]);
            }
        }
    }
    memset(dp2, -1, sizeof(dp2));
    for(ll i=0;i<=t;i++){
        dp2[i][0]=t;
    }
    for(ll i=0;i<n;i++){
        ll cur=n-1-i;
        ll tep=2*(abs(xx[2]-x[cur])+abs(yy[2]-y[cur]));
        ll tep2=2*(abs(xx[3]-x[cur])+abs(yy[3]-y[cur]));
        for(ll j=0;j<=t;j++){
            if(dp2[j][i]==-1) continue;
            if(tep<=dp2[j][i]){
                dp2[j][i+1]=max(dp2[j][i+1], dp2[j][i]-tep);
            }
            if(tep2<=j){
                dp2[j-tep2][i+1]=max(dp2[j-tep2][i+1], dp2[j][i]);
            }
        }
    }
    for(ll i=0;i<=n;i++){
        if(dp[0][i]>=0 && dp2[0][n-i]>=0){
            cout<<"Yes\n";
            return;
        }
    }
    cout<<"No\n";
    // memset(dp, -1, sizeof(dp));
    // dp[t][t][t]=t;
    // for(ll i=0;i<n;i++){
    //     memset(new_dp, -1, sizeof(new_dp));
    //     for(ll j=0;j<=t;j++){
    //         for(ll k=0;k<=t;k++){
    //             for(ll ii=0;ii<=t;ii++){
    //                 if(dp[j][k][ii]==-1) continue;
    //                 for(ll p=0;p<4;p++){
    //                     ll cur=2*(abs(xx[p]-x[i])+abs(yy[p]-y[i]));
    //                     if(p==0){
    //                         if(cur<=j){
    //                             new_dp[j-cur][k][ii]=max(new_dp[j-cur][k][ii], dp[j][k][ii]);
    //                         }
    //                     }
    //                     else if(p==1){
    //                         if(cur<=k){
    //                             new_dp[j][k-cur][ii]=max(new_dp[j][k-cur][ii], dp[j][k][ii]);
    //                         }
    //                     }
    //                     else if(p==2){
    //                         if(cur<=ii){
    //                             new_dp[j][k][ii-cur]=max(new_dp[j][k][ii-cur], dp[j][k][ii]);
    //                         }
    //                     }
    //                     else{
    //                         if(cur<=dp[j][k][ii]){
    //                             new_dp[j][k][ii]=max(new_dp[j][k][ii], dp[j][k][ii]-cur);
    //                         }
    //                     }
    //                 }
    //             }
    //         }
    //     }
    //     for(ll j=0;j<=t;j++){
    //         for(ll k=0;k<=t;k++){
    //             for(ll ii=0;ii<=t;ii++){
    //                 dp[j][k][ii]=new_dp[j][k][ii];
    //             }
    //         }
    //     }
    // }
    // bool ans=0;
    // for(ll i=0;i<=t;i++){
    //     for(ll j=0;j<=t;j++){
    //         for(ll k=0;k<=t;k++){
    //             if(dp[i][j][k]>=0){
    //                 ans=1;
    //             }
    //         }
    //     }
    // }
    // if(ans){
    //     cout<<"Yes\n";
    // }
    // else{
    //     cout<<"No\n";
    // }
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