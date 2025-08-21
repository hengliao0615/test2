#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

namespace{
    const ll mxN=605;
    int n, m;
    vll w, h, r;
    bool adj[mxN][mxN];
    ll mx[mxN], my[mxN];
    bool visitedx[mxN], visitedy[mxN];

    bool f1(ll x1, ll y1, ll x2, ll y2){
        return x1>=x2 && y1>=y2;
    }

    bool f2(ll x1, ll y1, ll r1){
        return 2*r1<=x1;
    }

    bool f3(ll r1, ll x1, ll y1){
        return 4*r1*r1>=x1*x1+y1*y1;
    }

    bool f4(ll r1, ll r2){
        return r1>=r2;
    }

    bool dfs(ll cur){
        if(visitedx[cur]) return false;
        visitedx[cur]=1;
        for(ll i=0;i<n+m;i++){
            if(adj[cur][i] && !visitedy[i]){
                visitedy[i]=1;
                if(my[i]==-1){
                    mx[cur]=i;
                    my[i]=cur;
                    return true;
                }
                else{
                    if(dfs(my[i])){
                        mx[cur]=i;
                        my[i]=cur;
                        return true;
                    }
                }
            }
        }
        return false;
    }
}

vector<vector<int>> minimum_stack(const vector<int> &W, const vector<int> &H, const vector<int> &R) {
    memset(adj, 0, sizeof(adj));
    memset(mx, -1, sizeof(mx));
    memset(my, -1, sizeof(my));
    n = W.size();
    m=R.size();
    // w=W;
    // h=H;
    // r=R;
    w=vll(n, 0);
    h=vll(n, 0);
    for(ll i=0;i<n;i++){
        w[i]=W[i];
        h[i]=H[i];
    }
    r=vll(m, 0);
    for(ll i=0;i<m;i++){
        r[i]=R[i];
    }
    for(ll i=0;i<n;i++){
        if(w[i]>h[i]) swap(w[i], h[i]);
        // v.pb({w[i], h[i], i});
    } 
    for(ll i=0;i<n;i++){
        for(ll j=0;j<n;j++){
            if(i==j) continue;
            if(f1(w[i], h[i], w[j], h[j])){
                if(i>j || w[i]!=w[j] || h[i]!=h[j]) adj[i][j]=1;
                // cout<<i<<' '<<j<<'\n';
            }
        }
    }
    // cout<<"dumb "<<w[2]<<' '<<h[2]<<' '<<r[1]<<'\n';
    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            // if(i==j) continue;
            if(f2(w[i], h[i], r[j])){
                adj[i][j+n]=1;
                // cout<<i<<' '<<j+n<<'\n';
            }
        }
    }
    for(ll i=0;i<m;i++){
        for(ll j=0;j<n;j++){
            // if(i==j) continue;
            if(f3(r[i], w[j], h[j])){
                adj[i+n][j]=1;
                // cout<<i+n<<' '<<j<<'\n';
            }
        }
    }
    for(ll i=0;i<m;i++){
        for(ll j=0;j<m;j++){
            if(i==j) continue;
            if(f4(r[i], r[j])){
                if(i>j || r[i]!=r[j]) adj[i+n][j+n]=1;
                // cout<<i+n<<' '<<j+n<<'\n';
            }
        }
    }
    // while(true){
    //     bool good=0;
        
        for(ll i=0;i<n+m;i++){
            if(mx[i]!=-1) continue;
            memset(visitedx, 0, sizeof(visitedx));
            memset(visitedy, 0, sizeof(visitedy));
            if(dfs(i)){
                // good=1;
                // break;
            }
        }
    //     if(!good) break;
    // }

    vector<vector<int>> re;
    ll pt=0;

    for(ll i=0;i<n+m;i++){
        
        if(my[i]==-1){
            ll cur=i;
            re.pb({});
            while(cur!=-1){
                re[pt].pb((int) cur);
                cur=mx[cur];
            }
            pt++;
        }
    }
    
    return re;
    
}