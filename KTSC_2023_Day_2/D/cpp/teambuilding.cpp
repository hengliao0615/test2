// #include "teambuilding.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define pll pair<ll, ll>
#define vll vector<ll>

typedef long long ll;

vector<long long> build_teams(vector<int> A1, vector<int> B1, vector<int> A2, vector<int> B2, vector<int> L1, vector<int> R1, vector<int> L2, vector<int> R2) {
	ll n=A1.size();
	ll m=A2.size();
	ll q=L1.size();
	vll re(q);
	for(ll rep=0;rep<q;rep++){
		for(ll i=L1[rep];i<=R1[rep];i++){
			for(ll j=L2[rep];j<=R2[rep];j++){
				re[rep]=max(re[rep], (ll) (A1[i]+A2[j])*(B1[i]+B2[j]));
				// cout<<(A1[i]+A2[j])*(B1[i]+B2[j])<<' ';
			}
			// cout<<idx<<' ';
		}
	}
	
	// cout<<'\n';
	return re;
}