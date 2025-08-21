#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

void solve(){
    cout<<1<<'\n';
    ll n;
    cin>>n;
    cout<<n<<'\n';
    vll a(n);
    for(auto &it:a){
        cin>>it;
    }
    vector<bool> done(n);
    vll id(n+1);
    vll ans(n, -1);
    for(ll i=0;i<n;i++){
        id[a[i]]=i;
    }
    ll flag=0;
    ll r=1;
    while(true){
        ll cnt=0;
        vll tep;
        for(ll i=0;i<n;i++){
            if(!done[i]){
                tep.pb(a[i]);
            }
        }
        if((ll) tep.size()<=1){
            break;
        }
        auto check=[&](ll id){
            if(flag==0){
                if(id>0 && tep[id-1]<tep[id]){
                    return true;
                } 
                if(id+1<(ll) tep.size() && tep[id+1]<tep[id]){
                    return true;
                }
            }
            else{
                if(id>0 && tep[id-1]>tep[id]){
                    return true;
                } 
                if(id+1<(ll) tep.size() && tep[id+1]>tep[id]){
                    return true;
                }
            }
            return false;
        };
        for(ll i=0;i<(ll) tep.size();i++){
            if(check(i)){
                done[id[tep[i]]]=1;
                ans[id[tep[i]]]=r;
            }
        }
        r++;
        flag^=1;
    }
    for(ll i=0;i<n;i++){
        cout<<ans[i]<<' ';
    }
    cout<<'\n';
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}