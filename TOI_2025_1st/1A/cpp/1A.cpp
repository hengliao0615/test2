#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=3e5+5;
const ll inf=1e18;

ll n, m;
ll ans;

vll v[mxN];
vector<pll> pts;
ll dumb2;

struct segtree{
  vll tree;
  ll treelen;

  void init(ll sz){
    treelen=sz+1;
    while(__builtin_popcount(treelen)!=1) treelen++;
    tree=vll(2*treelen, -inf);
  }

  void update(ll idx, ll val){
    ll tar=idx+treelen;
    tree[tar]=val;
    tar/=2;
    while(tar>0){
      tree[tar]=max(tree[2*tar], tree[2*tar+1]);
      tar/=2;
    }
  }

  ll getmax1(ll idx, ll low, ll high, ll qlow, ll qhigh){
    if(low>=qlow && high<=qhigh){
      return tree[idx];
    }
    if(low>qhigh || high<qlow){
      return -inf;
    }
    ll mid=(low+high)/2;
    return max(getmax1(2*idx, low, mid, qlow, qhigh),
    getmax1(2*idx+1, mid+1, high, qlow, qhigh));
  }

  ll getmax(ll qlow, ll qhigh){
    return getmax1(1, 0, treelen-1, qlow, qhigh);
  }

  ll bs1(ll idx, ll low, ll high, ll qlow, ll qhigh, ll val){
    if(tree[idx]<val){
      return -1LL;
    }
    if(low==high && low>=qlow && high<=qhigh){
      return low;
    }
    if(low>qhigh || high<qlow){
      return -1LL;
    }
    ll mid=(low+high)/2;
    ll re=bs1(2*idx+1, mid+1, high, qlow, qhigh, val);
    if(re>=0){
      return re;
    }
    return bs1(2*idx, low, mid, qlow, qhigh, val);
  }

  ll bs(ll idx, ll val){
    return bs1(1, 0, treelen-1, 0, idx, val);
  }
};

long long minimum_p(int N, const std::vector<int> &X, const std::vector<int> &Y) {
  n=N;
  m=X.size();
  for(ll i=0;i<m;i++){
    pts.pb({X[i], Y[i]});
  }
  segtree seg;
  seg.init(n+1);
  sort(pts.begin(), pts.end());
  for(auto &[x, y]:pts){
    v[y].pb(x);
    seg.update(y, x);
  }
  dumb2=m;
  ans=0;

  auto dis=[&](pll a, pll b){
    return a.F*(a.S-b.S)+b.S*(b.F-a.F);
  };
  // for(ll i=0;i<=n;i++){
  //   for(ll j=n;j>=0;j--){
  //     cnt[j][i]=dumb[j][i];
  //     if(j<n) cnt[j][i]+=cnt[j+1][i];
  //   }
  // }
  // for(ll i=n;i>=0;i--){
  //     for(ll j=0;j<=n;j++){
  //       cout<<cnt[j][i]<<' ';
  //     }
  //     cout<<'\n';
  //   }
  while(dumb2>0){
    ll x=0, y=n;
    while(x<n || y>0){
      // cout<<x<<' '<<y<<'\n';
      ll nxty=seg.bs(y, x);
      if(nxty==-1){
        ans+=dis(make_pair(x, y), make_pair(n, 0));
        break;
      }
      vector<pll> tep;
      ll nxtx=v[nxty].back();
      while(!v[nxty].empty() && v[nxty].back()>=x){
        tep.pb({v[nxty].back(), nxty});
        v[nxty].pop_back();
        dumb2--;
      }
      if(v[nxty].empty()){
        seg.update(nxty, -inf);
      }
      else{
        seg.update(nxty, v[nxty].back());
      }
      tep.pb({x, y});
      reverse(tep.begin(), tep.end());
      for(ll i=0;i<(ll) tep.size()-1;i++){
        ans+=dis(tep[i], tep[i+1]);
        // cout<<tep[i+1].F<<' '<<tep[i+1].S<<'\n';
      }
      x=nxtx;
      y=nxty;
      // if(dumb[x][y]==1){
      //   dumb2--;
      //   dumb[x][y]--;
      //   for(ll i=0;i<=x;i++){
      //     cnt[i][y]--;
      //   }
      // }
      // if(y==0){
      //   ans+=y;
      //   x++;
      // }
      // else if(x==n){
      //   ans+=x;
      //   y--;
      // }
      // else if(cnt[x][y]>0){
      //   ans+=y;
      //   x++;
      // }
      // else{
      //   ans+=x;
      //   y--;
      // }
    }
    // for(ll i=n;i>=0;i--){
    //   for(ll j=0;j<=n;j++){
    //     cout<<cnt[i][j]<<' ';
    //   }
    //   cout<<'\n';
    // }
  }
  // cout<<ans<<'\n';
  return ans;
}