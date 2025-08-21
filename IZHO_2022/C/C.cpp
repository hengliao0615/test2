#pragma GCC optimize("O3,Ofast")
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll mxN=5e4+5;
const ll LOG=33;
const ll inf=1e18;

ll n, k;
ll a[mxN];
ll c[mxN];
ll re;
ll o[mxN];
vll adj[mxN];
bool visited[mxN];

struct TRIE{
    vector<vll> pt;
    ll timer;
    vll cnt;
    vll v;

    void init(ll n){
        timer=0;
        pt=vector<vll> (n*LOG+10, vll(2, -1));
        v=vll (n*LOG+10);
        cnt=vll (n*LOG+10, 0);
        // is=vector<bool> (n*LOG+10, 0);
    }

    void add(ll tar, ll id){
        ll cur=0;
        for(ll i=LOG-1;i>=0;i--){
            ll bit=((tar>>i)&(1LL));
            if(pt[cur][bit]==-1){
                timer++;
                pt[cur][bit]=timer;
            }
            cur=pt[cur][bit];
            v[cur]=id;
            cnt[cur]++;
        }
    }

    void clr(){
        for(ll i=0;i<=timer;i++){
            pt[i][0]=-1;
            pt[i][1]=-1;
            cnt[i]=0;
            v[i]=0;
        }
        timer=0;
    }

    ll find_min(ll tar){
        ll re=0, cur=0;
        for(ll i=LOG-1;i>=0;i--){
            ll bit=((tar>>i)&(1LL));
            if(pt[cur][bit]!=-1){
                cur=pt[cur][bit];
            }
            else{
                re|=(1LL<<i);
                cur=pt[cur][bit^1];
            }
        }
        return re;
    }

    bool q(ll tar, ll id){
        // cout<<"qing "<<id<<'\n';
        ll cur=0;
        ll sum=0;
        for(ll i=LOG-1;i>=0;i--){
            ll bit=((a[id]>>i)&1LL);
            if((sum+(1LL<<i))<=tar){
                if(pt[cur][bit]!=-1){
                    if(cnt[pt[cur][bit]]>=2){
                        return false;
                    }
                    if(cnt[pt[cur][bit]]==1){
                        ll it=v[pt[cur][bit]];
                        adj[it].pb(id);
                        adj[id].pb(it);
                    }
                }
                sum+=(1LL<<i);
                // cout<<i<<' '<<(bit^1)<<'\n';
                if(pt[cur][bit^1]!=-1) cur=pt[cur][bit^1];
                else return true;
            }
            else{
                // cout<<i<<' '<<bit<<'\n';
                if(pt[cur][bit]!=-1) cur=pt[cur][bit];
                else return true;
            }
        }
        // cout<<"hi\n";
        if(cnt[cur]>=2){
            return false;
        }
        if(cnt[cur]==1){
            ll it=v[cur];
            adj[it].pb(id);
            adj[id].pb(it);
        }
        return true;
    }
};

TRIE trie;


void dfs(ll idx){
    for(ll i=0;i<k;i++){
        c[idx]=i;
        if(idx==n-1){
            ll tep=inf;
            for(ll j=0;j<n;j++){
                for(ll t=j+1;t<n;t++){
                    if(c[j]==c[t]) tep=min(tep, a[j]^a[t]);
                }
            }
            if(tep>re){
                // cout<<"can:\n";
                // cout<<tep<<'\n';
                re=tep;
                for(ll j=0;j<n;j++){
                    o[j]=c[j];
                    // cout<<c[j]<<' ';
                }
                // cout<<'\n';
            }
        }
        else{
            dfs(idx+1);
        }
    }
}

bool build(ll tar){
    tar--;
    for(ll i=0;i<n;i++){
        adj[i].clear();
    }
    trie.add(a[0], 0);
    for(ll i=1;i<n;i++){
        if(!trie.q(tar, i)){
            trie.clr();
            return false;
        }
        trie.add(a[i], i);
    }
    trie.clr();
    return true;
}

bool dfs2(ll cur, ll color){
    if(visited[cur]){
        return color==c[cur];
    }
    visited[cur]=1;
    c[cur]=color;
    for(auto &it:adj[cur]){
        if(!dfs2(it, color^1)){
            return false;
        }
    }
    return true;
}

bool check(){
    for(ll i=0;i<n;i++){
        visited[i]=0;
    }
    for(ll i=0;i<n;i++){
        if(!visited[i] && !dfs2(i, 0)){
            return false;
        }
    }
    return true;
}

void solve(){
    cin>>n>>k;
    for(ll i=0;i<n;i++){
        cin>>a[i];
    }
    if(n<=10 && k<=4){
        re=-inf;
        dfs(0);
        cout<<re<<'\n';
        for(ll i=0;i<n;i++){
            cout<<o[i]+1<<' ';
        }
        cout<<'\n';
        return;
    }
    if(k==1){
        TRIE trie;
        trie.init(n);
        trie.add(a[0], 0);
        ll ans=inf;
        for(ll i=1;i<n;i++){
            ans=min(ans, trie.find_min(a[i]));
            trie.add(a[i], i);
        }
        cout<<ans<<'\n';
        for(ll i=0;i<n;i++){
            cout<<1<<' ';
        }
        cout<<'\n';
        return;
    }
    else if(k==2){
        // build(4);
        // for(ll i=0;i<n;i++){
        //     cout<<"adj with "<<i<<'\n';
        //     for(auto &it:adj[i]){
        //         cout<<it<<' ';
        //     }
        //     cout<<'\n';
        // }
        trie.init(n);
        ll lef=0, rig=(1LL<<LOG);
        ll good=-1;
        while(lef<=rig){
            ll mid=(lef+rig)/2;
            if(!build(mid) || !check()){
                rig=mid-1;
            }
            else{
                good=mid;
                lef=mid+1;
            }
        }
        cout<<good<<'\n';
        build(good);
        check();
        for(ll i=0;i<n;i++){
            cout<<c[i]+1<<' ';
        }
        cout<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int t;
  cin>>t;

  while(t--){
    solve();
  }

  return 0;
}