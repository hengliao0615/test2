#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef int ll;

const ll mxN=31;

ll n, m;
string s[mxN];
bool need[mxN][mxN];
vector<array<ll, 2>> v;
bool done[mxN][mxN];
pll p[mxN][mxN];
ll cnt[7];
ll good[50];
ll a[mxN][mxN];
ll ans;


ll dx[4]={0, 1, 0, 1};
ll dy[4]={0, 0, 1, 1};
ll dx2[4]={1, 0, -1, 0};
ll dy2[4]={0, 1, 0, -1};


ll id(ll a, ll b){
    if(a==-1 || b==-1) return -1LL;
    if(a>b) swap(a, b);
    return a*7+b;
}

bool inside(ll xx, ll yy){
    return xx>=0 && xx<n && yy>=0 && yy<m;
}

bool check(ll idx1, ll idx2){
    bool re=1;
    auto inside2=[&](ll xx, ll yy){
        if(xx-idx1>=0 && xx-idx1<=1 && yy-idx2>=0 && yy-idx2<=1){
            return true;
        }
        return false;
    };
    for(ll i=idx1;i<idx1+2;i++){
        for(ll j=idx2;j<idx2+2;j++){
            ll xx=p[i][j].F;
            ll yy=p[i][j].S;
            if(inside2(xx, yy) && (xx<i || yy<j)){
                continue;
            }
            ll idx=id(a[i][j], a[xx][yy]);
            if(idx==-1) continue;
            if(good[idx]>0){
                re=0;
            }
            good[idx]++;
        }
    }
    return re;
}

void check2(ll idx1, ll idx2){
    auto inside2=[&](ll xx, ll yy){
        if(xx-idx1>=0 && xx-idx1<=1 && yy-idx2>=0 && yy-idx2<=1){
            return true;
        }
        return false;
    };
    for(ll i=idx1;i<idx1+2;i++){
        for(ll j=idx2;j<idx2+2;j++){
            ll xx=p[i][j].F;
            ll yy=p[i][j].S;
            if(inside2(xx, yy) && (xx<i || yy<j)){
                continue;
            }
            ll idx=id(a[i][j], a[xx][yy]);
            if(idx==-1) continue;
            good[idx]--;
        }
    }
}

void dfs(ll idx){
    if(idx>=14){
        ans++;
        return;
    }
    for(ll i=0;i<7;i++){
        if(cnt[i]>0){
            // cout<<"hi "<<idx<<' '<<i<<'\n';
            cnt[i]--;
            for(ll k=0;k<4;k++){
                ll xx=v[idx][0]+dx[k];
                ll yy=v[idx][1]+dy[k];
                a[xx][yy]=i;
            }
            if(check(v[idx][0], v[idx][1])){
                // cout<<"trying "<<idx<<' '<<i<<'\n';
                dfs(idx+1);
            }
            check2(v[idx][0], v[idx][1]);
            cnt[i]++;
            for(ll k=0;k<4;k++){
                ll xx=v[idx][0]+dx[k];
                ll yy=v[idx][1]+dy[k];
                a[xx][yy]=-1;
            }
        }
    }
}

bool dfs2(ll idx){
    if(idx>=14){
        return true;
    }
    for(ll i=0;i<7;i++){
        if(cnt[i]>0){
            // cout<<"hi "<<idx<<' '<<i<<'\n';
            cnt[i]--;
            for(ll k=0;k<4;k++){
                ll xx=v[idx][0]+dx[k];
                ll yy=v[idx][1]+dy[k];
                a[xx][yy]=i;
            }
            if(check(v[idx][0], v[idx][1])){
                // cout<<"trying "<<idx<<' '<<i<<'\n';
                if(dfs2(idx+1)){
                    return true;
                }
            }
            check2(v[idx][0], v[idx][1]);
            cnt[i]++;
            for(ll k=0;k<4;k++){
                ll xx=v[idx][0]+dx[k];
                ll yy=v[idx][1]+dy[k];
                a[xx][yy]=-1;
            }
        }
    }
    return false;
}

void solve(){
    memset(need, 0, sizeof(need));
    memset(done, 0, sizeof(done));
    memset(good, 0, sizeof(good));
    memset(a, -1, sizeof(a));
    cin>>n>>m;
    for(ll i=0;i<n;i++){
        cin>>s[i];
    }
    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            need[i][j]=0;
            if(s[i][j]!='.'){
                need[i][j]=1;
            }
        }
    }
    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            if(s[i][j]=='.') continue;
            for(ll k=0;k<4;k++){
                ll xx=i+dx2[k];
                ll yy=j+dy2[k];
                // if(inside2(i, j) || inside2(xx, yy)){
                if(inside(xx, yy) && s[i][j]==s[xx][yy]){
                    p[i][j]={xx, yy};
                }
            }
        }
    }
    // for(ll i=0;i<n;i++){
    //     for(ll j=0;j<m;j++){
    //         cout<<i<<' '<<j<<' '<<p[i][j].F<<' '<<p[i][j].S<<'\n';
    //     }
    // }
    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            if(need[i][j] && !done[i][j]){
                v.pb({i, j});
                for(ll k=0;k<4;k++){
                    ll x=i+dx[k];
                    ll y=j+dy[k];
                    done[x][y]=1;
                }
            }
        }
    }
    // for(auto &it:v){
    //     cout<<it[0]<<' '<<it[1]<<'\n';
    // }
    for(ll i=0;i<7;i++){
        cnt[i]=2;
    }
    ans=0;
    dfs(0);
    cout<<ans<<'\n';
    dfs2(0);
    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            if(a[i][j]==-1){
                cout<<'.';
            }
            else{
                cout<<a[i][j];
            }
        }
        cout<<'\n';
    }
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}