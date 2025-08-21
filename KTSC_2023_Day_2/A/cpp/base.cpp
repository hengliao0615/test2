// #include "base.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define pll pair<ll, ll>
#define vll vector<ll>

typedef long long ll;

const ll mod=1e9+7;
const ll mxN=3e5+5; // change

vector<pll> adj[mxN];
ll n;
set<ll> st[mxN];
set<ll> st2[mxN];
set<ll> st3[mxN];
ll ans;
ll c2[mxN];
ll minu[mxN];

void dfs(ll cur, ll par, ll w){
	// cout<<"at: "<<cur<<'\n';
	st[cur].insert(cur);
	st2[cur].insert(cur);
	st3[cur].insert(cur);
	ans+=c2[n]*w;
	ans%=mod;
	minu[cur]=c2[n-cur-1]+c2[cur];
	minu[cur]%=mod;
	for(auto &[chd, ww]:adj[cur]){
		if(chd==par) continue;
		dfs(chd, cur, ww);
		if(st[chd].size()>st[cur].size()){
			swap(st[chd], st[cur]);
			swap(minu[chd], minu[cur]);
			swap(st2[chd], st2[cur]);
			swap(st3[chd], st3[cur]);
		}
		for(auto &it:st[chd]){
			st[cur].insert(it);
			ll nxt=n;
			auto tep=st2[cur].lower_bound(it);
			if(tep!=st2[cur].end()){
				nxt=*tep;
			}
			ll pre=-1;
			tep=st3[cur].lower_bound(it);
			if(tep!=st3[cur].begin()){
				pre=*prev(tep);
			}
			minu[cur]-=c2[nxt-pre-1];
			minu[cur]%=mod;
			if(minu[cur]<0) minu[cur]+=mod;
			if(nxt==n && pre==-1){
				st2[cur].insert(it);
				st3[cur].insert(it);
				minu[cur]+=c2[n-it-1];
				minu[cur]%=mod;
				minu[cur]+=c2[it];
				minu[cur]%=mod;
			}
			else if(nxt==n){
				if(pre==it-1){
					st3[cur].erase(pre);
					st3[cur].insert(it);
					ll pre2=*prev(st2[cur].upper_bound(pre));
					minu[cur]+=pre-pre2+1;
					minu[cur]%=mod;
				}
				else{
					st2[cur].insert(it);
					st3[cur].insert(it);
					minu[cur]+=c2[it-pre-1];
					minu[cur]%=mod;
				}
				minu[cur]+=c2[n-it-1];
				minu[cur]%=mod;
			}
			else if(pre==-1){
				// cout<<"pre==-1\n";
				if(nxt==it+1){
					// cout<<"here\n";
					st2[cur].erase(nxt);
					st2[cur].insert(it);
					ll nxt2=*st3[cur].lower_bound(nxt);
					minu[cur]+=nxt2-nxt+1;
					minu[cur]%=mod;
				}
				else{
					st2[cur].insert(it);
					st3[cur].insert(it);
					minu[cur]+=c2[nxt-it-1];
					minu[cur]%=mod;
				}
				minu[cur]+=c2[it];
				minu[cur]%=mod;
			}
			else{
				if(pre==it-1 && nxt==it+1){
					ll pre2=*prev(st2[cur].upper_bound(pre));
					ll nxt2=*st3[cur].lower_bound(nxt);
					st3[cur].erase(pre);
					st2[cur].erase(nxt);
					minu[cur]+=nxt2-pre2;
					minu[cur]%=mod;
					minu[cur]+=(pre-pre2+1)*(nxt2-nxt+1);
					minu[cur]%=mod;
				}
				else if(pre==it-1){
					st3[cur].erase(pre);
					st3[cur].insert(it);
					ll pre2=*prev(st2[cur].upper_bound(pre));
					minu[cur]+=pre-pre2+1;
					minu[cur]%=mod;
					minu[cur]+=c2[nxt-it-1];
					minu[cur]%=mod;
				}
				else if(nxt==it+1){
					st2[cur].erase(nxt);
					st2[cur].insert(it);
					ll nxt2=*st3[cur].lower_bound(nxt);
					minu[cur]+=nxt2-nxt+1;
					minu[cur]%=mod;
					minu[cur]+=c2[it-pre-1];
					minu[cur]%=mod;
				}
				else{
					st2[cur].insert(it);
					st3[cur].insert(it);
					minu[cur]+=c2[it-pre-1];
					minu[cur]%=mod;
					minu[cur]+=c2[nxt-it-1];
					minu[cur]%=mod;
				}
			}
		}
		// cout<<cur<<" after "<<chd<<'\n';
		// for(auto &it:st[cur]){
		// 	cout<<it<<' ';
		// }
		// cout<<'\n';
		// cout<<"minu: "<<minu[cur]<<'\n';
	}
	ans-=minu[cur]*w;
	ans%=mod;
	if(ans<0) ans+=mod;
	// ll pre=-1;
	// ll cnt=0;
	// for(ll i=0;i<n;i++){
	// 	if(in[cur][i]!=pre){
	// 		ans-=c2[cnt]*w;
	// 		ans%=mod;
	// 		if(ans<0) ans+=mod;
	// 		cnt=0;
	// 	}
	// 	cnt++;
	// 	pre=in[cur][i];
	// }
	// ans-=c2[cnt]*w;
	// ans%=mod;
	// if(ans<0) ans+=mod;
}


int maintenance_costs_sum(vector<int> U, vector<int> V, vector<int> W) {
	n=(ll) U.size()+1;
	for(ll i=0;i<n-1;i++){
		adj[U[i]].pb({V[i], W[i]});
		adj[V[i]].pb({U[i], W[i]});
	}
	ans=0;
	for(ll i=0;i<=n;i++){
		c2[i]=(i*(i-1))/2;
		c2[i]%=mod;
	}
	dfs(0, -1, 0);
	return (int) ans;
}
