#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll mxN=2e5+5;

void solve(){
    ll n;
    cin>>n;
    vll a(n-1);
    for(auto &it:a){
        cin>>it;
    }
    vll b(n-1);
    for(auto &it:b){
        cin>>it;
    }
    vector<pll> v1[2];
    ll ty=-1;
    ll pre=-1;
    for(ll i=0;i<n-1;i++){
        if(a[i]!=ty){
            if(pre>=0){
                v1[ty].pb({pre, i-1});
            }
            ty=a[i];
            pre=i;
        }
    }
    v1[ty].pb({pre, n-2});
    vector<pll> v2[2];
    ty=-1;
    pre=-1;
    for(ll i=0;i<n-1;i++){
        if(b[i]!=ty){
            if(pre>=0){
                v2[ty].pb({pre, i-1});
            }
            ty=b[i];
            pre=i;
        }
    }
    v2[ty].pb({pre, n-2});

    auto qry=[&](ll l, ll r, ll type, ll flag){
        if(flag==1){
            ll lef=0, rig=(ll) v1[type].size()-1;
            ll good1=(ll) v1[type].size();
            while(lef<=rig){
                ll mid=(lef+rig)/2;
                if(v1[type][mid].S>=l){
                    good1=mid;
                    rig=mid-1;
                }
                else{
                    lef=mid+1;
                }
            }
            lef=0;
            rig=(ll) v1[type].size()-1;
            ll good2=-1;
            while(lef<=rig){
                ll mid=(lef+rig)/2;
                if(v1[type][mid].F<=r){
                    good2=mid;
                    lef=mid+1;
                }
                else{
                    rig=mid-1;
                }
            }
            return max(0LL, good2-good1+1);
        }
        else{
            ll lef=0, rig=(ll) v2[type].size()-1;
            ll good1=(ll) v2[type].size();
            while(lef<=rig){
                ll mid=(lef+rig)/2;
                if(v2[type][mid].S>=l){
                    good1=mid;
                    rig=mid-1;
                }
                else{
                    lef=mid+1;
                }
            }
            lef=0;
            rig=(ll) v2[type].size()-1;
            ll good2=-1;
            while(lef<=rig){
                ll mid=(lef+rig)/2;
                if(v2[type][mid].F<=r){
                    good2=mid;
                    lef=mid+1;
                }
                else{
                    rig=mid-1;
                }
            }
            return max(0LL, good2-good1+1);
        }
    };

    ll q;
    cin>>q;
    while(q--){
        ll c, d, e, f;
        cin>>c>>d>>e>>f;
        ll ans=0;
        if(c<e){
            e--;
            ans+=qry(c, e, 0, 1);
        }
        else if(c>e){
            c--;
            ans+=qry(e, c, 1, 1);
        }
        if(d<f){
            f--;
            ans+=qry(d, f, 0, 2);
        }
        else if(d>f){
            d--;
            ans+=qry(f, d, 1, 2);
        }
        cout<<ans<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}