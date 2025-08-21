#include <bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mod=1e9+7;
const ll mxN=2e5+5;
const ll LOG=33;

ll n, m, q;
ll siz;
vll con;

ll v[2*mxN];
ll cnt[2*mxN];
ll sum[2*mxN];
pll upt[mxN];

ll id(ll tar){
    return lower_bound(con.begin(), con.end(), tar)-con.begin();
}

ll pw(ll a, ll b){
    ll re=1;
    a%=mod;
    for(ll i=0;i<63;i++){ //could change if TLE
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

ll qry(ll a, ll b){
    ll f=id(a);
    ll s=id(b+1);
    if(f==s){
        if(v[f-1]){
            return b-a+1;
        }
        else{
            return 0LL;
        }
    }
    if(con[f]==a && con[s]==b+1){
        ll re=cnt[f]-cnt[s];
        return re;
    }
    else if(con[f]==a){
        ll re=cnt[f]-cnt[s-1];
        if(v[s-1]){
            re+=b-con[s-1]+1;
        }
        return re;
    }
    else if(con[s]==b+1){
        ll re=cnt[f]-cnt[s];
        if(v[f-1]){
            re+=con[f]-a;
        }
        return re;
    }
    else{
        ll re=cnt[f]-cnt[s-1];
        if(v[f-1]){
            re+=con[f]-a;
        }
        if(v[s-1]){
            re+=b-con[s-1]+1;
        }
        return re;
    }
}
ll qry2(ll a, ll b){
    ll f=id(a);
    ll s=id(b+1);
    // cout<<f<<' '<<con[f]<<'\n';
    // cout<<s<<' '<<con[s]<<'\n';
    if(f==s){
        if(v[f-1]){
            ll re=pw(2, b-a+1)-1;
            re%=mod;
            if(re<0) re+=mod;
            return re;
        }
        else{
            return 0LL;
        }
    }
    if(con[f]==a && con[s]==b+1){
        ll re=sum[f]-sum[s];
        if(re<0) re+=mod;
        re*=inv(pw(2, n-con[s]));
        re%=mod;
        return re;
    }
    else if(con[f]==a){
        ll re=sum[f]-sum[s-1];
        if(re<0) re+=mod;
        re*=inv(pw(2, n-con[s-1]));
        re%=mod;
        re*=pw(2, b-con[s-1]+1);
        re%=mod;
        if(v[s-1]){
            re+=pw(2, b-con[s-1]+1)-1;
            re%=mod;
            if(re<0) re+=mod;
        }
        return re;
    }
    else if(con[s]==b+1){
        ll re=sum[f]-sum[s];
        if(re<0) re+=mod;
        re*=inv(pw(2, n-con[s]));
        re%=mod;
        if(v[f-1]){
            re+=pw(2, b-a+1)-pw(2, b+1-con[f]);
            re%=mod;
            if(re<0) re+=mod;
        }
        return re;
    }
    else{
        ll re=sum[f]-sum[s-1];
        if(re<0) re+=mod;
        re*=inv(pw(2, n-con[s-1]));
        re%=mod;
        re*=pw(2, b-con[s-1]+1);
        re%=mod;
        if(v[f-1]){
            re+=pw(2, b-a+1)-pw(2, b+1-con[f]);
            re%=mod;
            if(re<0) re+=mod;
        }
        if(v[s-1]){
            re+=pw(2, b-con[s-1]+1)-1;
            re%=mod;
            if(re<0) re+=mod;
        }
        return re;
    }
}

void flip(ll a, ll b){
    ll f=id(a);
    ll s=id(b+1);
    v[f]^=1;
    v[s]^=1;
}

void solve(){
    memset(v, 0, sizeof(v));
    memset(cnt, 0, sizeof(cnt));
    memset(sum, 0, sizeof(sum));
    cin>>n>>m>>q;
    // cout<<mxN*LOG*3*12/1024/1024<<'\n';
    for(ll i=0;i<m;i++){
        cin>>upt[i].F>>upt[i].S;
        upt[i].F--;
        upt[i].S--;
    }
    con.pb(0);
    con.pb(n);
    for(ll i=0;i<m;i++){
        con.pb(upt[i].F);
        con.pb(upt[i].S+1);
    }
    sort(con.begin(), con.end());
    con.erase(unique(con.begin(), con.end()), con.end());
    for(ll i=0;i<m;i++){
        flip(upt[i].F, upt[i].S);
    }
    siz=con.size();
    for(ll i=0;i<siz;i++){
        if(i>0) v[i]^=v[i-1];
        if(i==siz-1) assert(v[i]==0);
        if(v[i]==1){
            cnt[i]=con[i+1]-con[i];
            sum[i]=pw(2, cnt[i])-1;
            if(sum[i]<0) sum[i]+=mod;
            // cout<<con[i]<<' '<<con[i+1]-1<<'\n';
        }
    }
    
    for(ll i=siz-3;i>=0;i--){
        sum[i]*=pw(2, n-con[i+1]);
        sum[i]%=mod;
        sum[i]+=sum[i+1];
        sum[i]%=mod;
        cnt[i]+=cnt[i+1];
    }
    // cout<<"sum 1 "<<sum[1]<<'\n';
    // cout<<"debug "<<qry2(1, 4)<<'\n';
    while(q--){
        ll l, r, k;
        cin>>l>>r>>k;
        l--; r--;
        // cout<<"on: "<<l<<' '<<r<<' '<<k<<'\n'; 
        if(qry(l, r)>=k){
            ll re=pw(2, k)-1;
            if(re<0) re+=mod;
            cout<<re<<'\n';
            continue;
        }
        ll lef=1, rig=k;
        ll good=-1;
        while(lef<=rig){
            ll mid=(lef+rig)/2;
            if(qry(l, r-mid)>=k-mid){
                good=mid;
                rig=mid-1;
            }
            else{
                lef=mid+1;
            }
        }
        assert(good!=-1);
        // cout<<"good "<<good<<'\n';
        ll ans=qry2(r-good+1, r)+pw(2, k)-pw(2, good);
        ans%=mod;
        if(ans<0) ans+=mod;
        cout<<ans<<'\n';
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();
    
    return 0;
}