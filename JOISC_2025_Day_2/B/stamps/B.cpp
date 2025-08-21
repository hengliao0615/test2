#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll inf=8e18;

struct BIT{
    vll tree;
    ll siz;

    void init(ll sz){
        siz=sz+1;
        tree=vll(siz, 0);
    }

    void update(ll idx, ll val){
        idx++;
        for(;idx<siz;idx+=(idx&(-idx))){
            tree[idx]+=val;
        }
    }

    ll getpre(ll idx){
        idx++;
        ll re=0;
        for(;idx>0;idx-=(idx&(-idx))){
            re+=tree[idx];
        }
        return re;
    }

    ll getsum(ll a, ll b){
        return getpre(b)-getpre(a-1);
    }
};

void solve(){
    ll n, x;
    cin>>n>>x;
    vll a(4*n);
    vll c(4*n);
    for(ll i=0;i<2*n;i++){
        cin>>a[i];
        a[i]--;
        a[i+2*n]=a[i];
    }
    for(ll i=0;i<2*n;i++){
        cin>>c[i];
        c[i+2*n]=c[i];
    }
    vll bad(2*n);
    vll lst(n);
    ll pre=0;
    vector<bool> done(n);
    BIT bit, bit2;
    bit.init(4*n);
    bit2.init(4*n);
    for(ll j=0;j<2*n;j++){
        if(done[a[j]]){
            pre++;
            bit2.update(j, 1);
        }
        else{
            bit.update(j, 1);
            bad[0]+=pre;
            done[a[j]]=1;
        }
        lst[a[j]]=j;
    }
    for(ll i=1;i<2*n;i++){
        bad[i]=bad[i-1];
        ll rem=a[i-1];
        bad[i]-=bit.getsum(lst[rem], 4*n-1);
        bad[i]+=bit2.getsum(0, lst[rem]-1);
        bit.update(i-1, -1);
        bit2.update(lst[rem], -1);
        bit.update(lst[rem], 1);
        lst[rem]=i+2*n-1;
        bit2.update(lst[rem], 1);
    }
    ll q;
    cin>>q;
    vector<pll> qry(q);
    vll ans(q);
    for(ll i=0;i<q;i++){
        cin>>qry[i].F;
        qry[i].F=n*n-qry[i].F;
        qry[i].S=i;
    }
    sort(qry.begin(), qry.end());
    auto compare=[&](ll f, ll s){
        return bad[f]<bad[s];
    };
    vll ord(2*n);
    for(ll i=0;i<2*n;i++){
        ord[i]=i;
    }
    sort(ord.begin(), ord.end(), compare);
    multiset<ll> st;
    for(ll i=0;i<2*n;i++){
        st.insert(c[i]+bad[i]*x);
    }
    ll pt=0;
    ll mn=inf;
    for(ll rep=0;rep<q;rep++){
        ll k=qry[rep].F;
        ll idx=qry[rep].S;
        while(pt<2*n && bad[ord[pt]]<=k){
            mn=min(mn, c[ord[pt]]);
            st.erase(st.find(c[ord[pt]]+bad[ord[pt]]*x));
            pt++;
        }
        ans[idx]=mn;
        if(!st.empty()){
            ans[idx]=min(ans[idx], *st.begin()-k*x);            
        }
    }
    for(ll i=0;i<q;i++){
        cout<<ans[i]<<'\n';
    }
    /*
    while(q--){
        ll k;
        cin>>k;
        k=n*n-k;
        ll ans=inf;
        for(ll i=0;i<2*n;i++){
            ll bad=0;
            ll pre=0;
            vector<bool> done(n);
            for(ll j=i;j<i+2*n;j++){
                if(done[a[j]]){
                    pre++;
                }
                else{
                    bad+=pre;
                    done[a[j]]=1;
                }
            }
            ll cur=c[i];
            if(bad>k){
                cur+=(bad-k)*x;
            }
            ans=min(ans, cur);
        }   
        cout<<ans<<'\n';
    }*/

}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}