#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll inf=8e18;

struct P{
    ll x, y;

    bool operator<(const P &tar) const{
        if(x!=tar.x) return x<=tar.x;
        return y<tar.y;
    }

    P operator+(const P &tar) const{
        return {x+tar.x, y+tar.y};
    }

    P operator-(const P &tar) const{
        return {x-tar.x, y-tar.y};
    }

    ll operator*(const P &tar) const{
        return x*tar.x+y*tar.y;
    }

    ll operator^(const P &tar) const{
        return x*tar.y-y*tar.x;
    }
};

ll sign(ll tar){
    if(tar>0) return 1LL;
    else if(tar==0) return 0LL;
    return -1LL;
}

void solve(){
    ll n;
    cin>>n;
    vector<P> a(n);
    for(ll i=0;i<n;i++){
        cin>>a[i].x>>a[i].y;
    }
    if(n<=2){
        cout<<0<<'\n';
        return;
    }
    sort(a.begin(), a.end());
    vll pre(n);
    ll area=0;
    vector<P> hull;
    hull.pb(a[0]);
    hull.pb(a[1]);
    for(ll i=2;i<n;i++){
        while((ll) hull.size()>=2 && ((hull[(ll) hull.size()-1]-hull[(ll) hull.size()-2])^(a[i]-hull[(ll) hull.size()-1]))>=0){
            area-=hull[(ll) hull.size()-1]^hull[(ll) hull.size()-2];
            area-=hull[0]^hull[(ll) hull.size()-1];
            hull.pop_back();
            area+=hull[0]^hull[(ll) hull.size()-1];
        }
        if((ll) hull.size()>=2){
            area-=hull[0]^hull[(ll) hull.size()-1];
        }
        hull.pb(a[i]);
        area+=hull[(ll) hull.size()-1]^hull[(ll) hull.size()-2];
        area+=hull[0]^hull[(ll) hull.size()-1];
        pre[i]+=area;
    }
    hull.clear();
    area=0;
    hull.pb(a[0]);
    hull.pb(a[1]);
    for(ll i=2;i<n;i++){
        while((ll) hull.size()>=2 && ((hull[(ll) hull.size()-1]-hull[(ll) hull.size()-2])^(a[i]-hull[(ll) hull.size()-1]))<=0){
            area-=hull[(ll) hull.size()-2]^hull[(ll) hull.size()-1];
            area-=hull[(ll) hull.size()-1]^hull[0];
            hull.pop_back();
            area+=hull[(ll) hull.size()-1]^hull[0];
        }
        if((ll) hull.size()>=2){
            area-=hull[(ll) hull.size()-1]^hull[0];
        }
        hull.pb(a[i]);
        area+=hull[(ll) hull.size()-2]^hull[(ll) hull.size()-1];
        area+=hull[(ll) hull.size()-1]^hull[0];
        pre[i]+=area;
    }
    vll suf(n);
    area=0;
    hull.clear();
    hull.pb(a[n-1]);
    hull.pb(a[n-2]);
    for(ll i=n-3;i>=0;i--){
        while((ll) hull.size()>=2 && ((hull[(ll) hull.size()-1]-hull[(ll) hull.size()-2])^(a[i]-hull[(ll) hull.size()-1]))<=0){
            area-=hull[(ll) hull.size()-2]^hull[(ll) hull.size()-1];
            area-=hull[(ll) hull.size()-1]^hull[0];
            hull.pop_back();
            area+=hull[(ll) hull.size()-1]^hull[0];
        }
        if((ll) hull.size()>=2){
            area-=hull[(ll) hull.size()-1]^hull[0];
        }
        hull.pb(a[i]);
        area+=hull[(ll) hull.size()-2]^hull[(ll) hull.size()-1];
        area+=hull[(ll) hull.size()-1]^hull[0];
        suf[i]+=area;
    }
    area=0;
    hull.clear();
    hull.pb(a[n-1]);
    hull.pb(a[n-2]);
    for(ll i=n-3;i>=0;i--){
        while((ll) hull.size()>=2 && ((hull[(ll) hull.size()-1]-hull[(ll) hull.size()-2])^(a[i]-hull[(ll) hull.size()-1]))>=0){
            area-=hull[(ll) hull.size()-1]^hull[(ll) hull.size()-2];
            area-=hull[0]^hull[(ll) hull.size()-1];
            hull.pop_back();
            area+=hull[0]^hull[(ll) hull.size()-1];
        }
        if((ll) hull.size()>=2){
            area-=hull[0]^hull[(ll) hull.size()-1];
        }
        hull.pb(a[i]);
        area+=hull[(ll) hull.size()-1]^hull[(ll) hull.size()-2];
        area+=hull[0]^hull[(ll) hull.size()-1];
        suf[i]+=area;
    }

    ll re=pre[n-1];

    for(ll i=0;i<n-1;i++){
        if(a[i].x!=a[i+1].x){
            re=min(re, pre[i]+suf[i+1]);
        }
    }

    cout<<(re+1)/2<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}