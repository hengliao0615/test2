#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

const ll inf=1e9;

void solve(){
    ll n, k;
    cin>>n>>k;
    vector<string> s(n);
    for(auto &it:s){
        cin>>it;
    }
    ll omnx=inf, omxx=-inf;
    ll omny=inf, omxy=-inf;
    vector<vll> a(n);
    ll mny=inf, mxy=-inf;
    ll mnx=inf, mxx=-inf;

    auto times=[&](ll x, ll y){
        if(x<0 || y<0) return 0LL;
        return x*y;
    };

    auto f=[&](ll curmnx, ll curmxx, ll curmny, ll curmxy, ll left){
        left=min(left, 2LL);
        ll re=0;
        if(curmnx!=inf){
            re=max(re, (curmxx-curmnx+1)*(curmxy-curmny+1));
        }
        if(left==1){
            re=max(re, times(curmxx-curmnx+1, max(curmxy, mxy)-curmny+1));
            re=max(re, times(curmxx-curmnx+1, curmxy-min(curmny, mny)+1));
        }
        else if(left==2){
            re=max(re, times(curmxx-curmnx+1, max(curmxy, mxy)-min(curmny, mny)+1));
        }
        return re;
    };

    for(ll i=0;i<n;i++){
        for(ll j=0;j<n;j++){
            if(s[i][j]=='1'){
                omnx=min(omnx, i);
                omxx=max(omxx, i);
                omny=min(omny, j);
                omxy=max(omxy, j);
            }
            else if(s[i][j]=='?'){
                a[i].pb(j);
                mnx=min(mnx, i);
                mxx=max(mxx, i);
                mny=min(mny, j);
                mxy=max(mxy, j);
            }
        }
    }
    if(k==0){
        if(omnx==inf){
            cout<<0<<'\n';
        }
        else{
            cout<<(omxx-omnx+1)*(omxy-omny+1)<<'\n';
        }
        return;
    }
    else if(k==1){
        ll ans=0;
        if(omnx!=inf){
            ans=max(ans, times(omxx-omnx+1, omxy-omny+1));
        }
        for(ll i=0;i<n;i++){
            for(auto &it:a[i]){
                ll curmnx=min(omnx, i);
                ll curmxx=max(omxx, i);
                ll curmny=min(omny, it);
                ll curmxy=max(omxy, it);
                ans=max(ans, times(curmxx-curmnx+1, curmxy-curmny+1));
            }
        }
        cout<<ans<<'\n';
    }
    else if(k==2){
        ll ans=0;
        if(omnx!=inf){
            ans=max(ans, times(omxx-omnx+1, omxy-omny+1));
        }
        for(ll l=0;l<n;l++){
            if(omnx!=l && a[l].empty()) continue;
            for(ll r=l;r<n;r++){
                if(omxx!=r && a[r].empty()) continue;
                if(omnx==l){
                    if(omxx==r){
                        ans=max(ans, f(l, r, omny, omxy, 2));
                    }
                    else{
                        ans=max(ans, f(l, r, min(omny, a[r][0]), omxy, 1));
                        ans=max(ans, f(l, r, omny, max(omxy, a[r].back()), 1));
                    }
                }
                else{
                    if(omxx==r){
                        ans=max(ans, f(l, r, min(omny, a[l][0]), omxy, 1));
                        ans=max(ans, f(l, r, omny, max(omxy, a[l].back()), 1));
                    }
                    else{
                        ans=max(ans, f(l, r, min(omny, a[l][0]), max(omxy, a[r].back()), 0));
                        ans=max(ans, f(l, r, min(omny, a[r][0]), max(omxy, a[l].back()), 0));
                    }
                }
            }
        }
        cout<<ans<<'\n';
    }
    else if(k==3){
        ll ans=0;
        if(omnx!=inf){
            ans=max(ans, times(omxx-omnx+1, omxy-omny+1));
        }
        for(ll l=0;l<n;l++){
            if(omnx!=l && a[l].empty()) continue;
            for(ll r=l;r<n;r++){
                if(omxx!=r && a[r].empty()) continue;
                if(omnx==l){
                    if(omxx==r){
                        ans=max(ans, f(l, r, omny, omxy, 3));
                    }
                    else{
                        ans=max(ans, f(l, r, min(omny, a[r][0]), omxy, 2));
                        ans=max(ans, f(l, r, omny, max(omxy, a[r].back()), 2));
                    }
                }
                else{
                    if(omxx==r){
                        ans=max(ans, f(l, r, min(omny, a[l][0]), omxy, 2));
                        ans=max(ans, f(l, r, omny, max(omxy, a[l].back()), 2));
                    }
                    else{
                        ans=max(ans, f(l, r, min(omny, a[l][0]), max(omxy, a[r].back()), 1));
                        ans=max(ans, f(l, r, min(omny, a[r][0]), max(omxy, a[l].back()), 1));
                    }
                }
            }
        }
        cout<<ans<<'\n';
    }
    else{
        ll ans=0;
        omnx=min(omnx, mnx);
        omxx=max(omxx, mxx);
        omny=min(omny, mny);
        omxy=max(omxy, mxy);
        if(omnx!=inf){
            ans=max(ans, times(omxx-omnx+1, omxy-omny+1));
        }
        cout<<ans<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int t;
  cin>>t;
  for(ll i=1;i<=t;i++){
    cout<<"Case #"<<i<<": ";
    solve();
  }

  return 0;
}



/*




*/