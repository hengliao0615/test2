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

ll adj[mxN][mxN];

void solve(int N, int M, vector<int> U, vector<int> V) {
  n=N;
  m=M;
  u=U;
  v=V;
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
  answer(b, a);
}
