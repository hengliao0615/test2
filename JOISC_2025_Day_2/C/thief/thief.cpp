#include "thief.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

const ll mxN=305;

ll n, m;
vector<ll> u;
vector<ll> v;
vll x;
ll timer;
ll l[mxN], r[mxN];
ll id[mxN];
ll node[mxN];

pll adj[mxN][mxN];

void dfs(ll cur, ll par){
  id[cur]=timer;
  node[timer]=cur;
  timer++;
  l[cur]=id[cur];
  r[cur]=id[cur];
  for(ll i=0;i<n;i++){
    if(adj[cur][i].S!=-1 && i!=par){
      x[adj[cur][i].F]=adj[cur][i].S;
      dfs(i, cur);
      r[cur]=r[i];
    }
  }
}

void solve(int N, int M, vector<int> U, vector<int> V) {
  n=N;
  m=M;
  u=U;
  v=V;
  x.resize(m);
  // memset(adj, -1, sizeof(adj));
  for(ll i=0;i<n;i++){
    for(ll j=0;j<n;j++){
      adj[i][j].S=-1;
    }
  }
  for(ll i=0;i<m;i++){
    adj[u[i]][v[i]]={i, 0};
    adj[v[i]][u[i]]={i, 1};
  }
  for(ll i=0;i<n;i++){
    timer=0;
    dfs(i, -1);
    if(query(x)==1){
      break;
    }
  }
  ll lef=0, rig=n-1;
  ll good=-1;
  while(lef<=rig){
    ll mid=(lef+rig)/2;
    for(ll i=0;i<mid;i++){
      ll cur=node[i];
      for(ll j=0;j<n;j++){
        if(adj[cur][j].S!=-1 && id[j]>id[cur]){
          x[adj[cur][j].F]=adj[cur][j].S^1;
        }
      }
    }
    for(ll i=mid;i<n;i++){
      ll cur=node[i];
      for(ll j=0;j<n;j++){
        if(adj[cur][j].S!=-1 && id[j]>id[cur]){
          x[adj[cur][j].F]=adj[cur][j].S;
        }
      }
    }
    if(query(x)==1){
      good=mid;
      lef=mid+1;
    }
    else{
      rig=mid-1;
    }
  }
  ll a=node[good];
  lef=0;
  rig=n-1;
  good=-1;
  while(lef<=rig){
    ll mid=(lef+rig)/2;
    for(ll i=0;i<=mid;i++){
      ll cur=node[i];
      for(ll j=0;j<n;j++){
        if(adj[cur][j].S!=-1 && id[j]<id[cur]){
          x[adj[cur][j].F]=adj[cur][j].S^1;
        }
      }
    }
    for(ll i=mid+1;i<n;i++){
      ll cur=node[i];
      for(ll j=0;j<n;j++){
        if(adj[cur][j].S!=-1 && id[j]<id[cur]){
          x[adj[cur][j].F]=adj[cur][j].S;
        }
      }
    }
    if(query(x)==1){
      good=mid;
      rig=mid-1;
    }
    else{
      lef=mid+1;
    }
  }
  ll b=node[good];
  answer(a, b);
  /*
  vll f, s;
  while(true){
    f.clear();
    s.clear();
    vll x(m);
    for(ll i=0;i<m;i++){
      if(rng()%2==1){
        f.pb(i);
        x[i]=1;
      }
      else{
        s.pb(i);
        x[i]=0;
      }
    }
    ll re=query(x);
    if(re==1){
      break;
    }
  }
  ll lef=-1, rig=f.size()-1;
  ll good=-1;
  while(lef<=rig){
    ll mid=(lef+rig)/2;
    vll x(m, 0);
    for(ll i=0;i<=mid;i++){
      x[f[i]]=1;
    }
    if(query(x)==1){
      good=mid;
      rig=mid-1;
    }
    else{
      lef=mid+1;
    }
  }
  ll b;
  if(good>-1) b=f[good]+1;
  else b=0;
  lef=-1;
  rig=s.size()-1;
  good=-1;
  while(lef<=rig){
    ll mid=(lef+rig)/2;
    vll x(m, 1);
    for(ll i=0;i<=mid;i++){
      x[s[i]]=0;
    }
    if(query(x)==1){
      good=mid;
      rig=mid-1;
    }
    else{
      lef=mid+1;
    }
  }
  ll a;
  if(good>-1){
    a=s[good]+1;
  }
  else{
    a=0;
  }
  answer(b, a);*/
}
