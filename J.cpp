#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll mxN=1e4+5;
const ll mod=1e9+7;

ll n;
ll r[mxN];
string s[mxN];
ll ans;

ll pw(ll a, ll b){
    ll re=1;
    a%=mod;
    for(ll i=0;i<63;i++){
        if(b&(1LL<<i)){
            re*=a;
            re%=mod;
        }
        a*=a;
        a%=mod;
    }
    return re;
}

ll inv(ll tar){
    return pw(tar, mod-2);
}

ll repstring(string a, ll b){
    ll len=a.length();
    ll teppw=pw(10, len);
    teppw-=1;
    if(teppw<0) teppw+=mod;
    ll tepval=pw(10, len*b);
    tepval-=1;
    if(tepval<0) tepval+=mod;
    ll co=tepval*inv(teppw);
    co%=mod;
    ll val=0;
    for(ll i=0;i<len;i++){
        val*=10;
        val%=mod;
        val+=a[i]-'0';
        val%=mod;
    }
    return (co*val)%mod;
}

void solve(){
    cin>>n;
    for(ll i=0;i<n;i++){
        cin>>r[i]>>s[i];
    }
    ans=0;
    ll times=1;
    ll val=0;
    ll pos=1;
    for(ll i=0;i<n;i++){
        vll v;
        ll len=s[i].length();
        for(ll j=0;j<len;j++){
            if(s[i][j]=='+' || s[i][j]=='-'){
                v.pb(j);
            }
        }
        if(!v.empty()){
            for(ll j=0;j<v[0];j++){
                if(s[i][j]=='*'){
                    times*=val;
                    times%=mod;
                    val=0;
                }
                else{
                    val*=10;
                    val%=mod;
                    val+=s[i][j]-'0';
                    val%=mod;
                }
            }
            times*=val;
            times%=mod;
            ans+=pos*times;
            ans%=mod;
            if(ans<0) ans+=mod;
            times=1;
            val=0;
            if(s[i][v[0]]=='+'){
                pos=1;
            }
            else{
                pos=-1;
            }
            for(ll j=0;j<(ll) v.size();j++){
                ll preidx=(j-1+(ll) v.size())%(ll) v.size();
                ll start=(v[preidx]+1)%len;
                val=0;
                times=1;
                if(s[i][v[preidx]]=='+'){
                    pos=1;
                }
                else{
                    pos=-1;
                }
                for(ll k=start;k!=v[j];k=(k+1)%len){
                    if(s[i][k]=='*'){
                        times*=val;
                        times%=mod;
                        val=0;
                    }
                    else{
                        val*=10;
                        val%=mod;
                        val+=s[i][k]-'0';
                        val%=mod;
                    }
                }
                times*=val;
                times%=mod;
                val=0;
                ll tep=times*pos;
                tep%=mod;
                if(tep<0) tep+=mod;
                if(j==0){
                    tep*=r[i]-1;
                    tep%=mod;
                }
                else{
                    tep*=r[i];
                    tep%=mod;
                }
                ans+=tep;
                ans%=mod;
                times=1;
                val=0;
            }
            if(s[i][v.back()]=='+'){
                pos=1;
            }
            else{
                pos=-1;
            }
            for(ll k=v.back()+1;k<len;k++){
                if(s[i][k]=='*'){
                    times*=val;
                    times%=mod;
                    val=0;
                }
                else{
                    val*=10;
                    val%=mod;
                    val+=s[i][k]-'0';
                    val%=mod;
                }
            }
        }
        else{
            vll v2;
            for(ll j=0;j<len;j++){
                if(s[i][j]=='*'){
                    v2.pb(j);
                }
            }
            if(v2.empty()){
                val*=pw(10, len*r[i]);
                val%=mod;
                val+=repstring(s[i], r[i]);
                val%=mod;
                // cout<<"hi done "<<repstring(s[i], r[i])<<'\n';
            }
            else{
                for(ll j=0;j<v2[0];j++){
                    val*=10;
                    val%=mod;
                    val+=s[i][j]-'0';
                    val%=mod;
                }
                times*=val;
                times%=mod;
                val=0;
                for(ll j=0;j<(ll) v2.size();j++){
                    ll preidx=(j-1+(ll) v2.size())%(ll) v2.size();
                    ll start=(v2[preidx]+1)%len;
                    val=0;
                    for(ll k=start;k!=v2[j];k=(k+1)%len){
                        val*=10;
                        val%=mod;
                        val+=s[i][k]-'0';
                        val%=mod;
                    }
                    if(j==0){
                        times*=pw(val, r[i]-1);
                        times%=mod;
                    }
                    else{
                        times*=pw(val, r[i]);
                        times%=mod;
                    }
                    val=0;
                }
                for(ll k=v2.back()+1;k<len;k++){
                    val*=10;
                    val%=mod;
                    val+=s[i][k]-'0';
                    val%=mod;
                }
            }
        }
        // cout<<"done "<<i<<'\n';
        // cout<<"ans: "<<ans<<'\n';
        // cout<<"pos: "<<pos<<'\n';
        // cout<<"val: "<<val<<'\n';
        // cout<<"times: "<<times<<'\n';
        // cout<<"______\n";
    }
    times*=val;
    times%=mod;
    ans+=pos*times;
    ans%=mod;
    if(ans<0) ans+=mod;
    cout<<ans<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}