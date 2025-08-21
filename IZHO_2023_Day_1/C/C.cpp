#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

void solve(){
    ll a, b;
    cin>>a>>b;
    if(a==1 && b==1){
        cout<<"3 3\n1 2\n";
        return;
    }
    else if(a==1 && b==2){
        cout<<"4 3\n2 4\n1 3\n";
        return;
    }
    /*
    if(a+b==4){
        ll n=5;
        cout<<5<<' '<<3<<'\n';
        vector<vll> adj(n+1);
        auto add_edge=[&](ll u, ll v){
            adj[u].pb(v);
        };
        add_edge(3, 4);
        add_edge(3, 5);
        if(a==1){
            add_edge(4, 1);
            add_edge(4, 2);
            add_edge(5, 2);
            add_edge(5, 2);
        }
        else if(a==2){
            add_edge(4, 1);
            add_edge(4, 1);
            add_edge(5, 2);
            add_edge(5, 2);
        }
        else{
            add_edge(4, 1);
            add_edge(4, 1);
            add_edge(5, 1);
            add_edge(5, 2);
        }
        for(ll i=3;i<=n;i++){
            for(auto &it:adj[i]){
                cout<<it<<' ';
            }
            cout<<'\n';
        }
    }
        */
    if(__builtin_popcount(a+b)==1){
        ll n=31-__builtin_clz(a+b)+2;
        cout<<n<<' '<<3<<'\n';
        vector<vll> adj(n+1);
        auto add_edge=[&](ll u, ll v){
            adj[u].pb(v);
        };
        for(ll i=3;i<n;i++){
            add_edge(i, i+1);
        }
        for(ll i=0;i<31-__builtin_clz(a+b);i++){
            if(a&(1LL<<i)){
                add_edge(n-i, 1);
            }
        }
        for(ll i=3;i<=n;i++){
            while(adj[i].size()<2){
                add_edge(i, 2);
            }
        }
        for(ll i=3;i<=n;i++){
            for(auto &it:adj[i]){
                cout<<it<<' ';
            }
            cout<<'\n';
        }
        return;
    }
    if(a+b<=32){
        ll n=a+b+1;
        cout<<n<<' '<<b+2<<'\n';
        vector<vll> adj(n+1);
        auto add_edge=[&](ll u, ll v){
            adj[u].pb(v);
        };
        add_edge(3, 1);
        add_edge(n, 2);
        for(ll i=3;i<n;i++){
            add_edge(i, i+1);
            add_edge(i+1, i);
        }
        for(ll i=3;i<=n;i++){
            for(auto &it:adj[i]){
                cout<<it<<' ';
            }
            cout<<'\n';
        }
        return;
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t, n;
    cin>>t>>n;

    while(t--){
        solve();
    }

    

    return 0;
}