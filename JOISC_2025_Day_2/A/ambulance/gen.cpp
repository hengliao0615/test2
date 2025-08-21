#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<> distr(1, 1e9);

ll rand(ll a, ll b){
    return distr(rng)%(b-a+1)+a;
}

void solve(){
    ll l=rand(5, 10);
    ll n=rand(5, 10);
    ll t=rand(10, 16);
    cout<<l<<' '<<n<<' '<<t<<'\n';
    for(ll i=0;i<n;i++){
        cout<<rand(1, l)<<' '<<rand(1, l)<<'\n';
    }
}   

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}