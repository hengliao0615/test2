#pragma GCC optimize("Ofast")
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

ll rand(ll a, ll b){
    return rng()%(b-a+1)+a;
}

const ll mxN=1e5+5;
const double mxM=2e6;
const double eps=1e-6;

ll n;
pair<double, double> a[mxN];
ll group[mxN];
array<double, 3> c[3];

double dist(pair<double, double> f, pair<double, double> s){
    return sqrt((f.F-s.F)*(f.F-s.F)+(f.S-s.S)*(f.S-s.S));
}

array<double, 3> cir(pair<double, double> f, pair<double, double> s, pair<double, double> t){
    double d1=(s.F*s.F+s.S*s.S)-(f.F*f.F+f.S*f.S);
    double d2=(t.F*t.F+t.S*t.S)-(s.F*s.F+s.S*s.S);
    double k=(double) 2*((t.S-s.S)*(s.F-f.F)-(s.S-f.S)*(t.F-s.F));
    pair<double, double> tep={((t.S-s.S)*d1-(s.S-f.S)*d2)/k, ((s.F-f.F)*d2-(t.F-s.F)*d1)/k};
    return {tep.F, tep.S, dist(tep, f)};
}

bool good1(array<double, 3> tar){
    return tar[0]>=0 && tar[0]<=mxM && tar[1]>=0 && tar[1]<=mxM && tar[2]>=0 && tar[2]<=mxM;
}

bool ff(ll lev){
    if(lev==3){
        // cout<<"hi\n";
        bool good=1;
        ll cnt=0;
        for(ll i=0;i<n;i++){
            if(group[i]==-1){
                good=0;
                cnt++;
            }
        }
        // cout<<cnt<<'\n';
        if(good){
            for(ll i=0;i<3;i++){
                for(ll j=0;j<3;j++){
                    cout<<c[i][j]<<' ';
                }
                cout<<'\n';
                // assert(good1(c[i]));
            }
            for(ll i=0;i<n;i++){
                cout<<group[i]+1;
            }
            cout<<'\n';
            exit(0);
        }
        else{
            return false;
        }
    }
    else if(lev==2){
        vll v;
        for(ll i=0;i<n;i++){
            if(group[i]==-1){
                v.pb(i);
            }
        }
        if(v.empty()){
            c[2]={0, 0, 0};
            ff(lev+1);
            return true;
        }
        else if((ll) v.size()==1){
            c[2]={a[v[0]].F, a[v[0]].S, 0};
            group[v[0]]=2;
            ff(lev+1);
            return true;
        }
        else if((ll) v.size()==2){
            c[2]={(a[v[0]].F+a[v[1]].F)/2, (a[v[0]].S+a[v[1]].S)/2, dist(a[v[0]], a[v[1]])/2};
            group[v[0]]=2;
            group[v[1]]=2;
            ff(lev+1);
            return true;
        }
        else{
            c[2]=cir(a[v[0]], a[v[1]], a[v[2]]);
            pair<double, double> cc={c[2][0], c[2][1]};
            if(!good1(c[2])) return false;
            for(ll i=0;i<n;i++){
                if(group[i]==-1){
                    if(abs(dist(a[i], cc)-c[2][2])<eps){
                        group[i]=2;
                    }
                }
            }
            if(ff(lev+1)){
                return true;
            }
            for(ll i=0;i<n;i++){
                if(group[i]==2){
                    group[i]=-1;
                }
            }
            return false;
        }
    }
    else if(lev==1){
        vll v;
        for(ll i=0;i<n;i++){
            if(group[i]==-1){
                v.pb(i);
            }
        }
        if(v.empty()){
            c[1]={0, 0, 0};
            ff(lev+1);
            return true;
        }
        else if((ll) v.size()==1){
            c[1]={a[v[0]].F, a[v[0]].S, 0};
            group[v[0]]=1;
            ff(lev+1);
            return true;
        }
        else if((ll) v.size()==2){
            c[1]={(a[v[0]].F+a[v[1]].F)/2, (a[v[0]].S+a[v[1]].S)/2, dist(a[v[0]], a[v[1]])/2};
            group[v[0]]=1;
            group[v[1]]=1;
            ff(lev+1);
            return true;
        }
        else{
            ll siz=(ll) v.size();
            for(ll rep=0;rep<5;rep++){
                if(rand(0, 3)!=1){
                    ll f=rand(0, siz-1);
                    ll s=rand(0, siz-1);
                    while(s==f){
                        s=rand(0, siz-1);
                    }
                    ll t=rand(0, siz-1);
                    while(t==f || t==s){
                        t=rand(0, siz-1);
                    }
                    c[1]=cir(a[v[f]], a[v[s]], a[v[t]]);
                    pair<double, double> cc={c[1][0], c[1][1]};
                    if(!good1(c[1])) continue;
                    for(ll i=0;i<n;i++){
                        if(group[i]==-1){
                            if(abs(dist(a[i], cc)-c[1][2])<eps){
                                group[i]=1;
                            }
                        }
                    }
                    if(ff(lev+1)){
                        return true;
                    }
                    for(ll i=0;i<n;i++){
                        if(group[i]==1){
                            group[i]=-1;
                        }
                    }
                }
                else{
                    ll f=rand(0, siz-1);
                    ll s=rand(0, siz-1);
                    while(s==f){
                        s=rand(0, siz-1);
                    }
                    c[1]={(a[v[f]].F+a[v[s]].F)/2, (a[v[f]].S+a[v[s]].S)/2, dist(a[v[f]], a[v[s]])/2};
                    pair<double, double> cc={c[1][0], c[1][1]};
                    if(!good1(c[1])) continue;
                    for(ll i=0;i<n;i++){
                        if(group[i]==-1){
                            if(abs(dist(a[i], cc)-c[1][2])<eps){
                                group[i]=1;
                            }
                        }
                    }
                    if(ff(lev+1)){
                        return true;
                    }
                    for(ll i=0;i<n;i++){
                        if(group[i]==1){
                            group[i]=-1;
                        }
                    }
                }
            }
            return false;
        }
    }
    else{
        vll v;
        for(ll i=0;i<n;i++){
            if(group[i]==-1){
                v.pb(i);
            }
        }
        if(v.empty()){
            c[0]={0, 0, 0};
            ff(lev+1);
            return true;
        }
        else if((ll) v.size()==1){
            c[0]={a[v[0]].F, a[v[0]].S, 0};
            group[v[0]]=0;
            ff(lev+1);
            return true;
        }
        else if((ll) v.size()==2){
            c[0]={(a[v[0]].F+a[v[1]].F)/2, (a[v[0]].S+a[v[1]].S)/2, dist(a[v[0]], a[v[1]])/2};
            group[v[0]]=0;
            group[v[1]]=0;
            ff(lev+1);
            return true;
        }
        else{
            ll siz=(ll) v.size();
            for(ll rep=0;rep<1000;rep++){
                if(rand(0, 4)!=0){
                    ll f=rand(0, siz-1);
                    ll s=rand(0, siz-1);
                    while(s==f){
                        s=rand(0, siz-1);
                    }
                    ll t=rand(0, siz-1);
                    while(t==f || t==s){
                        t=rand(0, siz-1);
                    }
                    c[0]=cir(a[v[f]], a[v[s]], a[v[t]]);
                    pair<double, double> cc={c[0][0], c[0][1]};
                    // cout<<f<<' '<<s<<' '<<t<<'\n';
                    // cout<<cc.F<<' '<<cc.S<<' '<<c[0][2]<<'\n';
                    // cout<<dist(a[v[f]], cc)<<'\n';
                    if(!good1(c[0])) continue;
                    for(ll i=0;i<n;i++){
                        if(group[i]==-1){
                            if(abs(dist(a[i], cc)-c[0][2])<eps){
                                group[i]=0;
                                // cout<<"hi2\n";
                            }
                        }
                    }
                    if(ff(lev+1)){
                        return true;
                    }
                    for(ll i=0;i<n;i++){
                        if(group[i]==0){
                            group[i]=-1;
                        }
                    }
                }
                else{
                    ll f=rand(0, siz-1);
                    ll s=rand(0, siz-1);
                    while(s==f){
                        s=rand(0, siz-1);
                    }
                    c[0]={(a[v[f]].F+a[v[s]].F)/2, (a[v[f]].S+a[v[s]].S)/2, dist(a[v[f]], a[v[s]])/2};
                    pair<double, double> cc={c[0][0], c[0][1]};
                    // cout<<f<<' '<<s<<' '<<t<<'\n';
                    // cout<<cc.F<<' '<<cc.S<<' '<<c[0][2]<<'\n';
                    // cout<<dist(a[v[f]], cc)<<'\n';
                    if(!good1(c[0])) continue;
                    for(ll i=0;i<n;i++){
                        if(group[i]==-1){
                            if(abs(dist(a[i], cc)-c[0][2])<eps){
                                group[i]=0;
                                // cout<<"hi2\n";
                            }
                        }
                    }
                    if(ff(lev+1)){
                        return true;
                    }
                    for(ll i=0;i<n;i++){
                        if(group[i]==0){
                            group[i]=-1;
                        }
                    }
                }
            }
            return false;
        }
    }
    return false;
}

void solve(){
    memset(group, -1, sizeof(group));
    cin>>n;
    for(ll i=0;i<n;i++){
        double xx, yy;
        cin>>xx>>yy;
        a[i].F=xx;
        a[i].S=yy;
    }
    cout<<setprecision(15)<<fixed;
    assert(ff(0));
    // array<double, 3> tep=cir({(double) 1, (double) 1}, {(double) 0, (double) 0}, {(double) 0, (double) 1});
    // cout<<tep[0]<<' '<<tep[1]<<'\n';
}

int main(){
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  solve();

  return 0;
}

