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
    return a+(rng()%(b-a+1));
}

void solve(){
    ll n=100, m=200, w=2;
    cout<<n<<' '<<m<<' '<<w<<'\n';
    for(ll i=0;i<n;i++){
        cout<<rand(1, 5)<<' ';
    }
    cout<<'\n';
    for(ll i=0;i<m;i++){
        ll u=rand(0, n-1);
        ll v;
        while(true){
            v=rand(0, n-1);
            if(v!=u) break;
        }
        cout<<u<<' '<<v<<' ';
        ll a=rand(1, 100);
        cout<<a<<' ';
        ll b=rand(a, 100);
        cout<<b<<' ';
        cout<<rand(1, 5)<<'\n';
    }
    for(ll i=0;i<w;i++){
        ll a=rand(1, 100);
        cout<<a<<' ';
        ll b=rand(a, 100);
        cout<<b<<'\n';
    }
}   

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}