#pragma GCC optimize("O3,Ofast")
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll inf=1e18;
const ll mxN=5e5+5;

struct segtree{
    vll tree;
    ll treelen;

    void init(ll siz){
        treelen=siz+1;
        while(__builtin_popcount(treelen)!=1){
            treelen++;
        }
        tree=vll(2*treelen, inf);
    }

    void update(ll idx, ll val){
        ll tar=treelen+idx;
        tree[tar]=val;
        tar/=2;
        while(tar>0){
            tree[tar]=min(tree[2*tar], tree[2*tar+1]);
            tar/=2;
        }
    }

    ll getmin1(ll idx, ll low, ll high, ll qlow, ll qhigh){
        if(low>=qlow && high<=qhigh){
            return tree[idx];
        }
        if(low>qhigh || high<qlow){
            return inf;
        }
        ll mid=(low+high)/2;
        return min(getmin1(2*idx, low, mid, qlow, qhigh), 
        getmin1(2*idx+1, mid+1, high, qlow, qhigh));
    }

    ll getmin(ll qlow, ll qhigh){
        return getmin1(1, 0, treelen-1, qlow, qhigh);
    }
};

segtree seg;

ll n, m;
array<ll, 3> v[mxN];
ll a[mxN];
vll con;
ll siz;
vll upt[3*mxN];

ll id(ll tar){
    return lower_bound(con.begin(), con.end(), tar)-con.begin();
}

void solve(){
    cin>>n>>m;
    for(ll i=n-1;i>=0;i--){
        cin>>v[i][0]>>v[i][1]>>v[i][2];
        con.pb(v[i][0]);
        con.pb(v[i][1]);
    }
    for(ll i=0;i<m;i++){
        cin>>a[i];
        con.pb(a[i]);
    }
    sort(con.begin(), con.end());
    con.erase(unique(con.begin(), con.end()), con.end());
    siz=con.size();
    seg.init(siz);
    for(ll i=m-1;i>=0;i--){
        upt[id(a[i])].pb(i);
    }
    for(ll i=0;i<siz;i++){
        if(!upt[i].empty()){
            ll tep=upt[i].back();
            upt[i].pop_back();
            seg.update(i, tep);
        }
    }
    ll ans=0;
    for(ll i=0;i<n;i++){
        ll cur=seg.getmin(id(v[i][0]), id(v[i][1]));
        if(cur==inf) continue;
        ans+=v[i][2];
        if(!upt[id(a[cur])].empty()){
            ll tep=upt[id(a[cur])].back();
            upt[id(a[cur])].pop_back();
            seg.update(id(a[cur]), tep);
        }
        else{
            seg.update(id(a[cur]), inf);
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