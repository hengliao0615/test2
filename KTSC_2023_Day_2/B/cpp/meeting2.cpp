// #include "meeting2.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define pll pair<ll, ll>
#define vll vector<ll>

typedef long long ll;

const ll inf=1e18;

const ll mod=1e9+7;

int count_removals(std::vector<int> s, std::vector<int> e){
	ll n=s.size();
	vector<pll> v(n);
	for(ll i=0;i<n;i++){
		s[i]--;
		e[i]--;
		v[i]={s[i], e[i]};
	}
	// ll re=0;
	// ll mn=inf;
	if(n<=20){
		// vector<bool> in(n);
		vector<pll> dp((1LL<<n), make_pair(0, inf));
		dp[0]={1, 0};
		for(ll mask=0;mask<(1LL<<n);mask++){
			ll add=0;
			vector<bool> in(4*n);
			for(ll j=0;j<n;j++){
				if((mask>>j)&1){
					for(ll k=2*s[j];k<=2*e[j];k++){
						in[k]=1;
					}
				}
			}
			bool pre=0;
			for(ll j=0;j<4*n;j++){
				if(!pre && in[j]){
					add++;
				}
				pre=in[j];
			}
			dp[mask].S+=add;
			for(ll i=0;i<n;i++){
				if(mask&(1LL<<i)) continue;
				
				ll tep=mask^(1LL<<i);
				// ll pre=0;
				
				if(dp[tep].S>dp[mask].S){
					dp[tep].S=dp[mask].S;
					dp[tep].F=dp[mask].F;
				}
				else if(dp[tep].S==dp[mask].S){
					dp[tep].F+=dp[mask].F;
					dp[tep].F%=mod;
				}
			}
		}
		return (int) dp[(1LL<<n)-1].F;
	}
	vector<pll> v;
   set<ll> st;
   for(ll i=0;i<n;i++){
    v.pb({s[i], e[i]});
   }
   sort(v.begin(), v.end());
   v.erase(unique(v.begin(), v.end()), v.end());
   if(good){
    st.clear();
    sort(v.begin(), v.end(), compare2);
    ll cnt=0;
    vll re;
    for(auto &[x, y]:v){
        auto tep=st.lower_bound(x);
        if(tep==st.end() || *tep>y){
            cnt++;
            for(ll i=x;i<=y;i++){
                re.pb(i);
            }
        }
        st.insert(y);
    }
    sort(re.begin(), re.end());
    return {cnt, re};
   }
}