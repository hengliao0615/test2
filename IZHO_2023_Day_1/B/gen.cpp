#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

typedef long long ll;

ll rand(ll a, ll b){
    return rng()%(b-a+1)+a;
}

void solve(){
    ll n=6;
    cout<<n<<'\n';
    vll ord(n);
    for(ll i=1;i<=n;i++){
        ord[i-1]=i;
    }
    shuffle(ord.begin(), ord.end(), rng);
    for(ll i=0;i<n-1;i++){
        cout<<ord[i]<<' '<<ord[i+1]<<'\n';
    }
    shuffle(ord.begin(), ord.end(), rng);
    for(ll i=0;i<n-1;i++){
        cout<<ord[i]<<' '<<ord[i+1]<<'\n';
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}