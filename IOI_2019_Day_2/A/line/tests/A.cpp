#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve(){
    ll n;
    cin>>n;
    vector<pll> a(n);
    for(auto &[x, y]:a){
        cin>>x>>y;
    }

    vector<pll> o(1e6);

    // vector<pll> f, s, k;

    // for(auto &[x, y]:a){
    //     if(abs(x-5e8)<10){
    //         k.pb({x, y});
    //     }
    //     else if(abs(x+y-1000000000)<10){
    //         f.pb({x, y});
    //     }
    //     else{
    //         s.pb({x, y});
    //     }
    // }

    // a.clear();

    // sort(f.begin(), f.end());

    // sort(s.begin(), s.end());

    // sort(k.begin(), k.end());

    // for(auto &it:f){
    //     a.pb(it);
    // }

    // for(auto &it:s){
    //     a.pb(it);
    // }

    // for(auto &it:k){
    //     a.pb(it);
    // }

    sort(a.begin(), a.end());
    
    for(ll dumb=0;dumb<1;dumb++){
        for(ll i=0;i<n;i+=10){
            ll r=min(i+10, n);
            shuffle(a.begin()+i, a.begin()+r, rng);
        }
        vector<bool> done(n);
        array<vector<pll>, 2> ans;
        for(ll org=0;org<2;org++){
            done=vector<bool> (n, 0);
            ll x=0, y=0;
            ll dir=org;
            for(ll rep=0;rep<n;rep++){
                if(dir==0){
                    bool good=0;
                    for(ll i=0;i<n;i++){
                        if(done[i]) continue;
                        if(a[i].S>y && a[i].F>x){
                            good=1;
                            ans[org].pb({x, a[i].S});
                            if(a[i].F>x) dir=1;
                            else dir=3;
                            x=a[i].F;
                            y=a[i].S;
                            done[i]=1;
                            break;
                        }
                    }
                    if(!good){
                        for(ll i=0;i<n;i++){
                            if(done[i]) continue;
                            if(a[i].S>y){
                                good=1;
                                ans[org].pb({x, a[i].S});
                                if(a[i].F>x) dir=1;
                                else dir=3;
                                x=a[i].F;
                                y=a[i].S;
                                done[i]=1;
                                break;
                            }
                        }
                    }
                    if(!good){
                        for(ll i=0;i<n;i++){
                            if(done[i]) continue;
                            ans[org].pb({x, y});
                            ans[org].pb({a[i].F, y});
                            if(a[i].S<y){
                                dir=2;
                            }
                            else{
                                dir=0;
                            }
                            x=a[i].F;
                            y=a[i].S;
                            done[i]=1;
                            break;
                        }
                    }
                }
                else if(dir==1){
                    bool good=0;
                    for(ll i=0;i<n;i++){
                        if(done[i]) continue;
                        if(a[i].F>x && a[i].S>y){
                            good=1;
                            ans[org].pb({a[i].F, y});
                            if(a[i].S>y) dir=0;
                            else dir=2;
                            x=a[i].F;
                            y=a[i].S;
                            done[i]=1;
                            break;
                        }
                    }
                    if(!good){
                        for(ll i=0;i<n;i++){
                            if(done[i]) continue;
                            if(a[i].F>x){
                                good=1;
                                ans[org].pb({a[i].F, y});
                                if(a[i].S>y) dir=0;
                                else dir=2;
                                x=a[i].F;
                                y=a[i].S;
                                done[i]=1;
                                break;
                            }
                        }
                    }
                    if(!good){
                        for(ll i=0;i<n;i++){
                            if(done[i]) continue;
                            ans[org].pb({x, y});
                            ans[org].pb({x, a[i].S});
                            if(a[i].F<x){
                                dir=3;
                            }
                            else{
                                dir=1;
                            }
                            x=a[i].F;
                            y=a[i].S;
                            done[i]=1;
                            break;
                        }
                    }
                }
                else if(dir==2){
                    bool good=0;
                    for(ll i=0;i<n;i++){
                        if(done[i]) continue;
                        if(a[i].S<y){
                            good=1;
                            ans[org].pb({x, a[i].S});
                            if(a[i].F>x) dir=1;
                            else dir=3;
                            x=a[i].F;
                            y=a[i].S;
                            done[i]=1;
                            break;
                        }
                    }
                    if(!good){
                        for(ll i=0;i<n;i++){
                            if(done[i]) continue;
                            ans[org].pb({x, y});
                            ans[org].pb({a[i].F, y});
                            if(a[i].S<y){
                                dir=2;
                            }
                            else{
                                dir=0;
                            }
                            x=a[i].F;
                            y=a[i].S;
                            done[i]=1;
                            break;
                        }
                    }
                }
                else{
                    bool good=0;
                    for(ll i=0;i<n;i++){
                        if(done[i]) continue;
                        if(a[i].F<x){
                            good=1;
                            ans[org].pb({a[i].F, y});
                            if(a[i].S>y) dir=0;
                            else dir=2;
                            x=a[i].F;
                            y=a[i].S;
                            done[i]=1;
                            break;
                        }
                    }
                    if(!good){
                        for(ll i=0;i<n;i++){
                            if(done[i]) continue;
                            ans[org].pb({x, y});
                            ans[org].pb({x, a[i].S});
                            if(a[i].F<x){
                                dir=3;
                            }
                            else{
                                dir=1;
                            }
                            x=a[i].F;
                            y=a[i].S;
                            done[i]=1;
                            break;
                        }
                    }
                }
                
            }
            ans[org].pb({x, y});
            // cout<<"org: "<<org<<'\n';
            // for(auto &it:ans[org]){
            //     cout<<it.F<<' '<<it.S<<'\n';
            // }
        }
        if(ans[0].size()>ans[1].size()) swap(ans[0], ans[1]);
        if(ans[0].size()<o.size()){
            o=ans[0];
        }
    }
    
    cout<<o.size()<<'\n';
    for(auto &[x, y]:o){
        cout<<x<<' '<<y<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}