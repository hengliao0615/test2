#include <bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mod=1e9+7;
const ll mxN=2e5+5;
const ll LOG=33;

int n, m, q;

int timer=0;

int tree[mxN*LOG*3];
int tree2[mxN*LOG*3];
bool lazy[mxN*LOG*3];

int pw(ll a, ll b){
    ll re=1;
    a%=mod;
    for(ll i=0;i<63;i++){ //could change if TLE
        if(b&(1LL<<i)){
            re*=a;
            re%=mod;
        }
        a*=a;
        a%=mod;
    }
    return (int) re;
}

int add_node(){
    timer++;
    return timer-1;
}

void update(int idx, int low, int high, int qlow, int qhigh){
    if(low>=qlow && high<=qhigh){
        tree[idx]=high-low+1-tree[idx];
        tree2[idx]=(((pw(2, high-low+1)-1)%mod)-tree2[idx])%mod;
        if(tree2[idx]<0) tree2[idx]+=mod;
        lazy[idx]^=1;
        return;
    }
    if(low>qhigh || high<qlow){
        return;
    }
    
}

void solve(){
    memset(tree, 0, sizeof(tree));
    memset(tree2, 0, sizeof(tree2));
    memset(lazy, 0, sizeof(lazy));
    cin>>n>>m>>q;
    // cout<<mxN*LOG*3*12/1024/1024<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();
    
    return 0;
}