#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define pll pair<ll, ll>
#define vll vector<ll>

typedef long long ll;

const ll inf=1e9+1;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<> ran(1, inf);

ll rand(ll a, ll b){
    return (ran(rng)%(b-a+1))+a;
}

void solve(){
    ll n=10;
    ll m=10;
    cout<<n<<' '<<m<<'\n';
    ll pre=0;
    ll pre2=inf;
    for(ll i=0;i<n;i++){
        ll cur1=rand(pre+1, inf);
        ll cur2=rand(1, pre2-1);
        cout<<cur1<<' '<<cur2<<'\n';
        pre=cur1;
        pre2=cur2;
    }
    pre=0;
    pre2=inf;
    for(ll i=0;i<m;i++){
        ll cur1=rand(pre+1, inf);
        ll cur2=rand(1, pre2-1);
        cout<<cur1<<' '<<cur2<<'\n';
        pre=cur1;
        pre2=cur2;
    }
    cout<<1<<'\n';
    cout<<0<<' '<<0<<' '<<0<<' '<<0<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}