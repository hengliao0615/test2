#include "particles.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

const ll mxN=2e5+5;

vll adj[mxN];
ll p[mxN];
bool good[mxN];
ll n;
ll d[mxN];
ll ans;
ll sum[mxN];

void dfs(ll cur, ll par, ll dep){
	d[cur]=dep;
	p[cur]=par;
	for(auto &chd:adj[cur]){
		if(chd==par) continue;
		dfs(chd, cur, dep+1);
	}
}
 
void initialize(int N, vector<int> A, vector<int> B){
	n=(ll) N;
	for(ll i=0;i<n-1;i++){
		adj[A[i]].pb(B[i]);
		adj[B[i]].pb(A[i]);
	}
	for(ll i=0;i<n;i++){
		good[i]=1;
		sum[i]=0;
	}
	dfs(0, -1, 0);
	ans=0;
}
 
int generate(int v, bool result){
	if(!result){
		good[v]=0;
		ll diff=-sum[v];
		ll cur=v;
		while(p[cur]!=-1 && good[p[cur]]){
			sum[cur]+=diff;
			cur=p[cur];
		}
		ans-=sum[cur]/2;
		sum[cur]+=diff;
		ans+=sum[cur]/2;
		for(auto &chd:adj[v]){
			if(chd==p[v]) continue;
			if(!good[chd]) continue;
			ans+=sum[chd]/2;
		}
	}
	else{
		ll cur=v;
		ll diff=1;
		while(p[cur]!=-1 && good[p[cur]]){
			sum[cur]+=diff;
			cur=p[cur];
		}
		ans-=sum[cur]/2;
		sum[cur]+=diff;
		ans+=sum[cur]/2;
	}
	return ans;
}
