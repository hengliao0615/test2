#include "thief.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

ll n, m;
vector<ll> u;
vector<ll> v;

void solve(int N, int M, vector<int> U, vector<int> V) {
  n=N;
  m=M;
  u=U;
  v=V;
  vll x(m, 0);
  ll re=query(x);
  if(re==1){
    ll lef=0, rig=m;
    ll a=-1;
    while(lef<=rig){
      ll mid=(lef+rig)/2;
      x=vll(m, 0);
      for(ll i=0;i<mid;i++){
        x[i]=1;
      }
      if(query(x)==1){
        a=mid;
        lef=mid+1;
      }
      else{
        rig=mid-1;
      }
    }
    lef=0;
    rig=m;
    ll b=-1;
    while(lef<=rig){
      ll mid=(lef+rig)/2;
      x=vll(m, 0);
      for(ll i=m-1;i>=mid;i--){
        x[i]=1;
      }
      if(query(x)==1){
        b=mid;
        rig=mid-1;
      }
      else{
        lef=mid+1;
      }
    }
    // cout<<a<<' '<<b<<'\n';
    answer(a, b);
  }
  else{
    ll lef=0, rig=m;
    ll b=-1;
    while(lef<=rig){
      ll mid=(lef+rig)/2;
      x=vll(m, 1);
      for(ll i=0;i<mid;i++){
        x[i]=0;
      }
      if(query(x)==1){
        b=mid;
        lef=mid+1;
      }
      else{
        rig=mid-1;
      }
    }
    lef=0;
    rig=m;
    ll a=-1;
    while(lef<=rig){
      ll mid=(lef+rig)/2;
      x=vll(m, 1);
      for(ll i=m-1;i>=mid;i--){
        x[i]=0;
      }
      if(query(x)==1){
        a=mid;
        rig=mid-1;
      }
      else{
        lef=mid+1;
      }
    }
    answer(a, b);
  }
}
