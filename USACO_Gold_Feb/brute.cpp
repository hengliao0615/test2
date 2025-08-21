#include <bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=16;
const ll inf=1e18;

ll n, m;

bool adj[mxN][mxN];
bool adj2[mxN][mxN];

void solve(){
    cin>>n>>m;
    for(ll i=0;i<m;i++){
        ll u, v;
        cin>>u>>v;
        u--;
        v--;
        adj[u][v]=1;
        adj[v][u]=1;
    }
    ll fc=0;
    ll pt1=0;
    for(ll i=0;i<n;i++){
        for(ll j=i+1;j<n;j++){
            if(adj[i][j]){
                fc|=(1LL<<pt1);
            }
            pt1++;
        }
    }
    ll dumb=n*(n-1)/2;
    ll ans=inf;
    ll cnt=0;
    for(ll mask=0;mask<(1LL<<dumb);mask++){
        memset(adj2, 0, sizeof(adj2));
        ll pt=0;
        for(ll i=0;i<n;i++){
            for(ll j=i+1;j<n;j++){
                if(mask&(1LL<<pt)){
                    adj2[i][j]=1;
                    adj2[j][i]=1;
                }
                pt++;
            }
        }
        bool good=1;
        for(ll i=0;i<n;i++){
            for(ll j=i+1;j<n;j++){
                if(adj2[i][j]){
                    for(ll k=0;k<n;k++){
                        if(k==i || k==j) continue;
                        if(!(adj2[i][k] || adj2[j][k])){
                            good=0;
                            break;
                        }
                    }   
                    if(!good) break;
                }
            }
            if(!good) break;
        }
        if(good){
            cnt++;
            ans=min(ans, (ll) __builtin_popcount(mask^fc));
        }
        
    }
    cout<<cnt<<'\n';
    cout<<ans<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();
    
    return 0;
}