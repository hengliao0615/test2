#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll inf=1e18;

std::vector<std::string> reveal(const std::vector<std::string> &P);

ll ceil_div(ll a, ll b){
    return (a+b-1)/b;
}

pll f(ll tar){
    ll lg=31-__builtin_clz(tar);
    lg++;
    return {lg, tar*lg-(1<<lg)-tar};
}

string missing_string(int n, int m) {
    vector<vll> dp(n+1, vll(m+1, inf));
    vector<vector<pll>> par(n+1, vll(m+1, make_pair(-1, -1)));
    dp[0][0]=0;
    for(ll i=0;i<n;i++){
        for(ll j=0;j<=m;j++){
            if(dp[i][j]==inf) continue;
            for(ll add=1;i+add<=n;add++){
                auto [x, y]=f(add);
                if(j+x>m) continue;
                ll val=dp[i][j]+y;
                if(dp[i+add][j+x]>val){
                    dp[i+add][j+x]=val;
                    par[i+add][j+x]={i, j};
                }
            }
        }
    }
    vll block(n);
    vector<vll> a(n, vll(m));
    vll len(n);
    ll lef=n;
    ll bits=m;
    ll pt=0;
    while(lef>0){
        auto [prel, bitsl]=par[lef][bits];
        ll take=dp[lef][bits]-dp[prel][bitsl];
        ll d=lef-prel;
        for(ll i=prel;i<lef;i++){
            block[i]=pt;
            len[i]=ceil_div(take, d);
            d--;
            take-=len[i];
        }
        pt++;
        lef=prel;
        bits=bitsl;
    }
    pt=0;
    ll pre=block[0];
    for(ll i=0;)
    vector<string> P(n);
    ll pt=0;
    for(ll i=0;i<n;i+=dumb){
        if(i+dumb>n) break;
        for(ll j=i;j<i+dumb && j<n;j++){
            P[j]=f(pt, pt+b-1);
        }
        pt+=b;
    }
    if(n%dumb!=0){
        ll dick2=n/dumb*dumb;
        if(pt+b<=m){
            for(ll i=dick2;i<n;i++){
                P[i]=f(pt, pt+b-1);
            }
        }
        else{
            for(ll i=dick2;i<n;i++){
                P[i]=f(pt, m-1);
            }
        }
    }
    // cout<<"P:\n";
    // for(ll i=0;i<n;i++){
    //     cout<<P[i]<<'\n';
    // }
    // cout<<"b: "<<b<<'\n';
    // cout<<"dumb: "<<dumb<<'\n';
    vector<string> re = reveal(P);
    string ans;
    pt=0;
    for(ll i=0;i<n;i+=dumb){
        if(i+dumb>n) break;
        vll st;
        for(ll j=i;j<i+dumb && j<n;j++){
            st.pb(j);
        }
        for(ll j=pt;j<pt+b;j++){
            ll cnt=0;
            for(auto &it:st){
                if(re[it][j]=='1') cnt++;
            }
            ll thr=ceil_div((ll) st.size(), 2);
            if(cnt>=thr){
                ans+='0';
                vll new_st;
                for(auto &it:st){
                    if(re[it][j]=='0') new_st.pb(it); 
                }
                st=new_st;
            }
            else{
                ans+='1';
                vll new_st;
                for(auto &it:st){
                    if(re[it][j]=='1') new_st.pb(it); 
                }
                st=new_st;
            }
        }
        pt+=b;
    }
    if(n%dumb!=0){
        ll dick2=n/dumb*dumb;
        if(pt+b<=m){
            vll st;
            for(ll i=dick2;i<n;i++){
                st.pb(i);
            }
            for(ll j=pt;j<pt+b;j++){
                ll cnt=0;
                for(auto &it:st){
                    if(re[it][j]=='1') cnt++;
                }
                ll thr=ceil_div((ll) st.size(), 2);
                if(cnt>=thr){
                    ans+='0';
                    vll new_st;
                    for(auto &it:st){
                        if(re[it][j]=='0') new_st.pb(it); 
                    }
                    st=new_st;
                }
                else{
                    ans+='1';
                    vll new_st;
                    for(auto &it:st){
                        if(re[it][j]=='1') new_st.pb(it); 
                    }
                    st=new_st;
                }
            }
            pt+=b;
        }
        else{
            vll st;
            for(ll i=dick2;i<n;i++){
                st.pb(i);
            }
            for(ll j=pt;j<m;j++){
                ll cnt=0;
                for(auto &it:st){
                    if(re[it][j]=='1') cnt++;
                }
                ll thr=ceil_div((ll) st.size(), 2);
                if(cnt>=thr){
                    ans+='0';
                    vll new_st;
                    for(auto &it:st){
                        if(re[it][j]=='0') new_st.pb(it); 
                    }
                    st=new_st;
                }
                else{
                    ans+='1';
                    vll new_st;
                    for(auto &it:st){
                        if(re[it][j]=='1') new_st.pb(it); 
                    }
                    st=new_st;
                }
            }
            pt=m;
        }
    }
    // if(m%2==1){
    //     assert(pt==m-1);
    //     if(re[n-1][m-1]=='1'){
    //         ans+='0';
    //     }
    //     else{
    //         ans+='1';
    //     }
    //     pt++;
    // }
    // assert(pt==m);
    for(ll i=pt;i<m;i++){
        ans+='0';
    }
    // cout<<"ans: "<<ans<<'\n';
    return ans;
}