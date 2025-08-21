// #include "particles.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

const ll mxN=2e5+5;

struct segtree{
	vll tree;
	ll treelen;

	void init(ll sz){
		treelen=sz+1;
		while(__builtin_popcount(treelen)!=1) treelen++;
		tree=vll(2*treelen, 0);
	}

	void update1(ll idx, ll low, ll high, ll qlow, ll qhigh, ll val){
		if(low>=qlow && high<=qhigh){
			tree[idx]+=val;
			return;
		}
		if(low>qhigh || high<qlow){
			return;
		}
		ll mid=(low+high)/2;
		update1(2*idx, low, mid, qlow, qhigh, val);
		update1(2*idx+1, mid+1, high, qlow, qhigh, val);
	}

	void update(ll qlow, ll qhigh, ll val){
		update1(1, 0, treelen-1, qlow, qhigh, val);
	}

	ll getsum(ll idx){
		ll tar=idx+treelen;
		ll re=0;
		while(tar>0){
			re+=tree[tar];
			tar/=2;
		}
		return re;
	}
};

struct segtree2{
	vll tree;
	ll treelen;

	void init(ll sz){
		treelen=sz+1;
		while(__builtin_popcount(treelen)!=1) treelen++;
		tree=vll(2*treelen, 0);
	}

	void update1(ll idx, ll low, ll high, ll qlow, ll qhigh, ll val){
		if(low>=qlow && high<=qhigh){
			tree[idx]=max(tree[idx], val);
			return;
		}
		if(low>qhigh || high<qlow){
			return;
		}
		ll mid=(low+high)/2;
		update1(2*idx, low, mid, qlow, qhigh, val);
		update1(2*idx+1, mid+1, high, qlow, qhigh, val);
	}

	void update(ll qlow, ll qhigh, ll val){
		update1(1, 0, treelen-1, qlow, qhigh, val);
	}

	ll getmax(ll idx){
		ll tar=idx+treelen;
		ll re=0;
		while(tar>0){
			re=max(re, tree[tar]);
			tar/=2;
		}
		return re;
	}
};

vll adj[mxN];
ll p[mxN];
bool good[mxN];
ll n;
ll d[mxN];
ll ans;
ll sum[mxN];
ll id[mxN];
ll node[mxN];
ll sz[mxN];
ll timer;
ll tp[mxN];
ll hv[mxN];
ll l[mxN], r[mxN];

segtree seg;
segtree2 seg2;

void dfs(ll cur, ll par, ll dep){
	d[cur]=dep;
	p[cur]=par;
	sz[cur]=1;
	for(auto &chd:adj[cur]){
		if(chd==par) continue;
		dfs(chd, cur, dep+1);
		sz[cur]+=sz[chd];
	}
}

void dfs2(ll cur, ll par){
	id[cur]=timer;
	node[timer]=cur;
	l[cur]=id[cur];
	r[cur]=id[cur];
	timer++;
	ll mx=0, idx=-1;
	hv[cur]=-1;
	for(auto &chd:adj[cur]){
		if(chd==par) continue;
		if(sz[chd]>mx){
			idx=chd;
			mx=sz[chd];
		}
	}
	if(idx!=-1){
		hv[cur]=idx;
		// tp[idx]=tp[cur];
		dfs2(idx, cur);
		r[cur]=max(r[cur], r[idx]);
	}
	for(auto &chd:adj[cur]){
		if(chd==idx || chd==par) continue;
		dfs2(chd, cur);
		r[cur]=max(r[cur], r[chd]);
	}
}

void dfs3(ll cur, ll par){
	if(hv[cur]!=-1){
		tp[hv[cur]]=tp[cur];
		dfs3(hv[cur], cur);
	}
	for(auto &chd:adj[cur]){
		if(chd==par || chd==hv[cur]) continue;
		tp[chd]=chd;
		dfs3(chd, cur);
	}
}

void upt(ll u, ll v, ll val){
	while(tp[v]!=tp[u]){
		seg.update(id[tp[v]], id[v], val);
		v=p[tp[v]];
	}
	seg.update(id[u], id[v], val);
}
 
void initialize(int N, vector<int> A, vector<int> B){
	n=(ll) N;
	seg.init(n);
	seg2.init(n);
	for(ll i=0;i<n-1;i++){
		adj[A[i]].pb(B[i]);
		adj[B[i]].pb(A[i]);
	}
	for(ll i=0;i<n;i++){
		good[i]=1;
		sum[i]=0;
	}
	dfs(0, -1, 0);
	timer=0;
	// tp[0]=0;
	dfs2(0, -1);
	tp[0]=0;
	dfs3(0, -1);
	ans=0;
}
 
int generate(int v, bool result){
	
	if(!result){
		good[v]=0;
		ll diff=-seg.getsum(id[v]);
		ll cur=node[seg2.getmax(id[v])];
		// while(p[cur]!=-1 && good[p[cur]]){
		// 	// sum[cur]+=diff;
		// 	cur=p[cur];
		// }
		ans-=seg.getsum(id[cur])/2;
		// sum[cur]+=diff;
		upt(cur, v, diff);
		ans+=seg.getsum(id[cur])/2;
		for(auto &chd:adj[v]){
			if(chd==p[v]) continue;
			if(!good[chd]) continue;
			seg2.update(l[chd], r[chd], id[chd]);
			ans+=seg.getsum(id[chd])/2;
		}
	}
	else{
		ll cur=node[seg2.getmax(id[v])];
		ll diff=1;
		// while(p[cur]!=-1 && good[p[cur]]){
		// 	// sum[cur]+=diff;
		// 	cur=p[cur];
		// }
		ans-=seg.getsum(id[cur])/2;
		// sum[cur]+=diff;
		upt(cur, v, diff);
		ans+=seg.getsum(id[cur])/2;
	}
	return ans;
}
