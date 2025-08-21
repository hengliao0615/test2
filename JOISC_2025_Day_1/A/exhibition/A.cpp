#include<bits/stdc++.h>
using namespace std;

#define F firsst
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=1e5+5;

ll n, m;
ll a[mxN];
ll l[mxN];
ll r[mxN];
ll ans[mxN];
// bool cur[mxN];
ll cnt[mxN];

bool compare(pll aa, pll bb){
    return aa.S<bb.S;
}

ll f(vector<pll> &v){
    sort(v.begin(), v.end(), compare);
    ll pre=-1;
    ll re=0;
    for(auto &[x, y]:v){
        if(x>pre){
            re++;
            pre=y;
        }
    }
    return re;
}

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
    for(ll i=n;i>=1;i--){
        if(cnt[i]>0){
            // memset(cur, 0, sizeof(cur));
            vector<pll> cur;
            for(ll j=0;j<m;j++){
                if(ans[j]==-1){
                    vector<pll> tep=cur;
                    tep.pb({l[j], r[j]});
                    if(f(tep)<=cnt[i]){
                        cur=tep;
                        ans[j]=i;
                    }
                }
            }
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