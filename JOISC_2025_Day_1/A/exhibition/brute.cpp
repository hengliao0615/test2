#include<bits/stdc++.h>
using namespace std;

#define F firsst
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=1e5+5;
const ll inf=1e18;

struct segtree{
    vector<vll> tree;
    vll pt;
    vll ans;
    ll treelen;

    void init(ll siz){
        treelen=siz+1;
        while(__builtin_popcount(treelen)!=1) treelen++;
        tree.resize(2*treelen);
        pt.resize(2*treelen);
        ans=vll(treelen, -1);
    }

    void ins(ll idx, ll val){
        ll tar=idx+treelen;
        while(tar>0){
            tree[tar].pb(val);
            // pt[tar]++;
            tar/=2;
        }
    }

    ll getmin1(ll idx, ll low, ll high, ll qlow, ll qhigh){
        if(low>=qlow && high<=qhigh){
            while(pt[idx]<tree[idx].size() && ans[tree[idx][pt[idx]]]!=-1) pt[idx]++;
            if(pt[idx]>=tree[idx].size()) return inf;
            return tree[idx][pt[idx]]; 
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

struct segtree2{
    vector<vll> tree;
    vll pt;
    vll ans;
    ll treelen;

    void init(ll siz){
        treelen=siz+1;
        while(__builtin_popcount(treelen)!=1) treelen++;
        tree.resize(2*treelen);
        pt.resize(2*treelen);
        ans=vll(treelen, -1);
    }

    void ins1(ll idx, ll low, ll high, ll qlow, ll qhigh, ll val){
        if(low>=qlow && high<=qhigh){
            tree[idx].pb(val);
            return;
        }
        if(low>qhigh || high<qlow){
            return;
        }
        ll mid=(low+high)/2;
        ins1(2*idx, low, mid, qlow, qhigh, val);
        ins1(2*idx+1, mid+1, high, qlow, qhigh, val);
    }

    void ins(ll qlow, ll qhigh, ll val){
        ins1(1, 0, treelen-1, qlow, qhigh, val);
    }


    ll getmin(ll idx){
        ll tar=treelen+idx;
        ll re=inf;
        while(tar>0){
            while(pt[tar]<tree[tar].size() && ans[tree[tar][pt[tar]]]!=-1) pt[tar]++;
            if(pt[tar]<tree[tar].size())
                re=min(re, tree[tar][pt[tar]]);
            tar/=2;
        }
        return re;
    }
};

ll n, m;
ll a[mxN];
ll l[mxN];
ll r[mxN];

// bool cur[mxN];
ll cnt[mxN];
ll ans[mxN];

segtree seg;
segtree2 seg2;

void solve(){
    cin>>n>>m;
    // a.resize(n);
    for(ll i=0;i<n;i++){
        cin>>a[i];
        cnt[a[i]]++;
    }
    for(ll i=0;i<m;i++){
        cin>>l[i]>>r[i];
        l[i]--; r[i]--;
        ans[i]=-1;
    }

    seg.init(n);
    seg2.init(n);

    for(ll i=0;i<m;i++){
        seg.ins(l[i], i);
        seg.ins(r[i], i);
        seg2.ins(l[i], r[i], i);
    }

    // assert(false);

    for(ll i=n;i>=1;i--){
        ll lef=0, rig=n-1;
        while(true){
            ll cur=min(min(seg.getmin(lef, rig), seg2.getmin(lef)), seg2.getmin(rig));
            if(cur==inf) break;
            ans[cur]=i;
            seg.ans[cur]=i;
            seg2.ans[cur]=i;
            lef=max(lef, l[cur]);
            rig=min(rig, r[cur]);
        }
    }
    
    for(ll i=0;i<m;i++){
        cout<<ans[i]<<'\n';
    }
}   

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}