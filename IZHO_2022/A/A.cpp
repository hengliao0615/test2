#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll mxN=3e5+5;
const ll inf=1e18;

ll n;
ll tep[mxN];
vll dp[mxN];
ll mx[mxN];
ll dp2[mxN];

ll sign(ll tar){
    if(tar>0) return 1LL;
    else if(tar==0) return 0LL;
    else return -1LL;
}

bool check(ll lef, ll rig){
    auto it=lower_bound(dp[lef].begin(), dp[lef].end(), rig);
    if(it==dp[lef].end()) return false;
    return (*it)==rig;
}

void solve(){
    cin>>n;
    for(ll i=0;i<n;i++){
        dp[i].clear();
    }
    for(ll i=0;i<n;i++){
        cin>>tep[i];
    }
    vll a;
    a.pb(tep[0]);
    a.pb(tep[1]);
    for(ll i=2;i<n;i++){
        if(a[(ll) a.size()-1]==a[(ll) a.size()-2] && tep[i]==a[(ll) a.size()-1]){
            continue;
        }
        a.pb(tep[i]);
    }
    n=a.size();
    if(n<=2){
        cout<<n<<'\n';
        return;
    }
    mx[n-1]=n-1;
    mx[n-2]=n-1;
    for(ll i=n-3;i>=0;i--){
        if(sign(a[i+2]-a[i+1])==sign(a[i+1]-a[i])){
            mx[i]=mx[i+1];
        }
        else{
            mx[i]=i+1;
        }
    }

    auto id=[&](ll tar, ll lef, ll rig, ll flag){
        ll good=-1;
        while(lef<=rig){
            ll mid=(lef+rig)/2;
            if(a[mid]*flag>=tar*flag){
                good=mid;
                rig=mid-1;
            }
            else{
                lef=mid+1;
            }
        }
        if(good==-1 || a[good]!=tar){
            return -1LL;
        }
        return good;
    };

    for(ll i=n-2;i>=0;i--){
        dp[i].pb(i+1);
        ll cur=i+1;
        while(cur<=mx[i]){
            ll nxt=2*a[cur]-a[i];
            ll idx=id(nxt, i, mx[i], sign(a[mx[i]]-a[i]));
            if(idx==-1) break;
            if(check(cur, idx)){
                cur=idx;
                dp[i].pb(cur);
            }
            else{
                break;
            }
        }
    }

    dp2[0]=1;
    dp2[1]=2;
    for(ll i=2;i<n;i++){
        dp2[i]=inf;
    }
    for(ll i=1;i<n;i++){
        if(check(0, i)){
            dp2[i]=2;
        }
        for(auto &it:dp[i]){
            dp2[it]=min(dp2[it], dp2[i]+1);
        }
    }
    cout<<dp2[n-1]<<'\n';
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