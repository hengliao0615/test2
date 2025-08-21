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
        return x*tar.y+y*tar.x;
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
    vector<>
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}