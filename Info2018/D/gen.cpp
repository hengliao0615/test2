#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

ll rand(ll a, ll b){
    return rng()%(b-a+1)+a;
}

void solve(){
    cout<<1<<'\n';
    ll n=rand(7, 10);
    cout<<n<<'\n';
    for(ll i=2;i<=n;i++){
        cout<<i<<' '<<rand(1, i-1)<<'\n';
    }
    for(ll i=1;i<=n;i++){
        ll tep=rand(0, 2);
        if(tep==0){
            cout<<-1<<' ';
        }
        else if(tep==1){
            cout<<0<<' ';
        }
        else{
            cout<<1<<' ';
        }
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