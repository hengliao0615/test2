#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

struct P{
    ll x, y;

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

    bool operator<(const P &tar) const{
        if(x!=tar.x) return x<tar.x;
        return y<tar.y;
    }
};

ll sign(ll tar){
    if(tar>0) return 1LL;
    else if(tar==0) return 0LL;
    return -1LL;
}

ll tri(P a, P b, P c){
    return (b-a)^(c-a);
}

ll dis2(P a){
    return a.x*a.x+a.y*a.y;
}

bool p_on_seg(P a, P b, P c){
    return ((c-a)^(c-b))==0 && (c-a)*(c-b)<=0;
}

bool seg_inter(P a, P b, P c, P d){
    if(p_on_seg(a, b, c) || p_on_seg(a, b, d) || 
    p_on_seg(c, d, a) || p_on_seg(c, d, b)){
        return true;
    }
    return sign(tri(a, b, c))*sign(tri(a, b, d))<0 &&
    sign(tri(c, d, a))*sign(tri(c, d, b))<0; 
}

void solve(){
    ll n;
    cin>>n;
    vector<P> a(n);
    for(ll i=0;i<n;i++){
        cin>>a[i].x>>a[i].y;
    }
    cout<<setprecision(10)<<fixed;
    
    sort(a.begin(), a.end());
    vector<P> low;
    for(auto &it:a){
        while((ll) low.size()>=2 && ((low[(ll) low.size()-1]-low[(ll) low.size()-2])^(it-low[(ll) low.size()-2]))<=0){
            low.pop_back();
        }
        low.pb(it);
    }
    low.pop_back();
    reverse(a.begin(), a.end());
    vector<P> high;
    for(auto &it:a){
        while((ll) high.size()>=2 && ((high[(ll) high.size()-1]-high[(ll) high.size()-2])^(it-high[(ll) high.size()-2]))<=0){
            high.pop_back();
        }
        high.pb(it);
    }
    high.pop_back();
    vector<P> hull=low;
    for(auto &it:high){
        hull.pb(it);
    }
    ll siz=hull.size();
    if(siz==2){
        cout<<sqrt((double) dis2(hull[1]-hull[0]))<<'\n';
        return;
    }
    auto nxt=[&](ll tar){
        return (tar+1)%siz;
    };
    ll pt=1;
    ll ans=0;
    for(ll i=0;i<siz;i++){
        while(tri(hull[i], hull[nxt(i)], hull[nxt(pt)])>=tri(hull[i], hull[nxt(i)], hull[pt])){
            pt=nxt(pt);
        }
        ans=max(ans, dis2(hull[i]-hull[pt]));
        ans=max(ans, dis2(hull[nxt(i)]-hull[pt]));
    }
    cout<<sqrt((double) ans)<<'\n';
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}