#include "grid_encoding.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

void send(vector<vector<int>> a){
    ll n=a.size();
    for(ll j=0;j<n;j++){
        select(j, j);
        if(j<n-1) select(j+1, j);
    }
}


vector<vector<int>> reconstruct(vector<vector<int>> b){
    ll n=b.size();
    vll adj(n, -1);
    for(ll j=0;j<n;j++){
        ll id0=-1, id1=-1;
        for(ll i=0;i<n;i++){
            if(b[i][j]==0){
                id0=i;
            }
            else if(b[i][j]==1){
                id1=i;
            }
        }
        if(id0!=-1 && id1!=-1) adj[id0]=id1;
    }
    for(ll j=0;j<n;j++){
        ll cur=-1;
        for(ll i=0;i<n;i++){
            if(b[i][j]==1){
                cur=i;
                break;
            }
        }
        // assert(cur!=-1);
        while(cur!=-1){
            b[cur][j]=1;
            cur=adj[cur];
        }
        for(ll i=0;i<n;i++){
            if(b[i][j]==-1){
                b[i][j]=0;
            }
        }
    }
    return b;
}
