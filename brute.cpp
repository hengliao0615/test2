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

    ll q;
    cin>>q;
    while(q--){
        ll c, d, e, f;
        cin>>c>>d>>e>>f;
        ll ans=0;
        if(c<e){
            bool pre=0;
            for(ll i=c;i<e;i++){
                if(a[i]==0){
                    if(!pre){
                        pre=1;
                        ans++;
                    }
                }
                else{
                    pre=0;
                }
            }
        }
        else if(c>e){
            bool pre=0;
            for(ll i=c-1;i>=e;i--){
                if(a[i]==1){
                    if(!pre){
                        pre=1;
                        ans++;
                    }
                }
                else{
                    pre=0;
                }
            }
        }
        if(d<f){
            bool pre=0;
            for(ll i=d;i<f;i++){
                if(b[i]==0){
                    if(!pre){
                        pre=1;
                        ans++;
                    }
                }
                else{
                    pre=0;
                }
            }
        }
        else if(d>f){
            bool pre=0;
            for(ll i=d-1;i>=f;i--){
                if(b[i]==1){
                    if(!pre){
                        pre=1;
                        ans++;
                    }
                }
                else{
                    pre=0;
                }
            }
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