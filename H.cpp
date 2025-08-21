#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

ll n, m, k;

map<pll, ll> con;

bool inside(ll x, ll y){
    return x>=1 && x<=n && y>=1 && y<=m;
}

bool bad(ll x, ll y){
    return con[{x, y}]>0;
}

ll ceil_div(ll a, ll b){
    return (a+b-1)/b;
}

void solve(){
    cin>>n>>m>>k;
    ll t;
    cin>>t;
    for(ll i=0;i<t;i++){
        ll x, y;
        cin>>x>>y;
        con[{x, y}]++;
    }
    if(k<ceil_div(n, 2)){
        cout<<-1<<'\n';
        return;
    }
    k-=ceil_div(n, 2);
    ll ans=0;
    for(ll i=3;i<=m;i+=2){
        for(ll j=1;j<=n;j+=2){
            bool good=0;
            for(ll dx=-1;dx<=1;dx++){
                ll x=j+dx;
                ll y=i-1;
                if(inside(x, y) && !bad(x, y)){
                    good=1;
                    break;
                }
            }
            if(good){
                ans++;
            }
            else{
                if(k>0){
                    ans++;
                    k--;
                }
                else{
                    ans+=2;
                }
            }
        }
    }
    if(k>0){
        ans=max(0LL, ans-k);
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