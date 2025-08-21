#pragma GCC optimize("Ofast,unroll-loops")
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

const ll inf=1e9;
const ll dumb=2;
const ll mxM=1e5+5;
const ll mxM2=1e8+5;
const ll mxN=7e6+5;

ll n, m;
vector<pair<ll, pll>> u, v;
bool stupid[4*mxM];
ll id3[2*mxM2];
ll slope[mxN];
ll b[mxN];
ll curs[mxN];
ll curb[mxN];
vector<ll> updt[4*mxM];
vll con2;
ll dsu[4*mxM];
ll dick[4*mxM];
bool done[4*mxM];
ll qry[4*mxM];
vll dick2[mxN];


ll find_set(ll tar){
    if(dsu[tar]<0) return tar;
    return dsu[tar]=find_set(dsu[tar]);
}


void unite(ll aa, ll bb){
    ll f=find_set(aa);
    ll s=find_set(bb);
    if(abs(dsu[f])<abs(dsu[s])){
        swap(f, s);
    }
    dsu[f]+=dsu[s];
    dick[f]=max(dick[f], dick[s]);
    dsu[s]=f;
}

ll id2(ll x, ll y){
    return x*m+y;
}

pll getxy(ll tar){
    return {tar/m, tar%m};
}


ll id(ll tar){
    return tar+2*mxM;
}

int maximum_length(const std::vector<int> &UX, const std::vector<int> &UY, 
                   const std::vector<int> &DX, const std::vector<int> &DY) {
    n = UX.size() / 2;
    m = DX.size() / 2;
    u.resize(n);
    v.resize(m);
    memset(stupid, 0, sizeof(stupid));
    memset(slope, 0, sizeof(slope));
    memset(b, 0, sizeof(b));
    for(ll i=0;i<n;i++){
        u[i]={UY[2*i], {UX[2*i], UX[2*i+1]}};
    }

    for(ll i=0;i<m;i++){
        v[i]={-DY[2*i], {DX[2*i], DX[2*i+1]}};
    }

    auto inter=[&](pll &a, pll &b){
        return max(0, min(a.S, b.S)-max(a.F, b.F));
    };

    auto f=[&](){
        ll pt=0;
        ll re=0;
        ll mn=inf;
        for(ll i=0;i<n;i++){
            while(pt<m && v[pt].S.F<u[i].S.S){
                ll tep=inter(u[i].S, v[pt].S);
                if(tep>0){
                    if(u[i].F+v[pt].F<mn){
                        mn=u[i].F+v[pt].F;
                        re=tep;
                    }
                    else if(u[i].F+v[pt].F==mn){
                        re+=tep;
                    }
                }
                pt++;
            }
            if(pt>0) pt--;
        }
        // cout<<"mn: "<<mn<<'\n';
        return re;
    };

    ll mx=v[m-1].S.S-u[0].S.F;
    ll mn=v[0].S.F-u[n-1].S.S;


    for(ll i=0;i<4*mxM;i++){
        dsu[i]=-1;
        dick[i]=i;
    }

    ll ans=0;
    // vll con;
    // con.pb(v[0].S.F-u[0].S.F);
    stupid[id(v[0].S.F-u[0].S.F)]=1;
    for(ll j=0;j<m;j++){
        // if(abs(v[j].S.S-u[0].S.F)<(mx-mn)/dumb){
            // con.pb(v[j].S.S-u[0].S.F);
            stupid[id(v[j].S.S-u[0].S.F)]=1;
        // }
    }
    for(ll i=0;i<n;i++){
        // if(abs(v[0].S.F-u[i].S.S)<(mx-mn)/dumb){
            stupid[id(v[0].S.F-u[i].S.S)]=1;
        // }
    }
    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            // if(abs(v[j].S.S-u[i].S.S)<(mx-mn)/dumb){
                stupid[id(v[j].S.S-u[i].S.S)]=1;
            // }
        }
    }

    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            updt[id(v[j].S.S-u[i].S.S)].pb(id2(i, j));
            updt[id(v[j].S.F-u[i].S.S)].pb(id2(i, j));
            updt[id(v[j].S.S-u[i].S.F)].pb(id2(i, j));
            updt[id(v[j].S.F-u[i].S.F)].pb(id2(i, j));
            id3[v[j].F+u[i].F]++;
            // con2.pb(v[j].F+u[i].F);
        }
    }
    ll timer=0;
    for(ll i=0;i<2*mxM2;i++){
        if(id3[i]){
            id3[i]=timer;
            timer++;
        }
    }

    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            
        }
    }

    for(ll i=0;i<n;i++){
        for(ll j=0;j<m;j++){
            ll pt=id(v[j].S.F-u[i].S.S)+1;
            if(done[pt]){
                pt=dick[find_set(pt)];
            }
            while(pt<id(v[j].S.S-u[i].S.F)){
                done[pt]=1;
                qry[pt]=id3[v[j].F+u[i].F];
                
                if(done[pt]){
                    pt=dick[find_set(pt)];
                }
            }
        }
    }
    // sort(con2.begin(), con2.end());
    // con2.erase(unique(con2.begin(), con2.end()), con2.end());

    priority_queue<ll, vll, greater<ll>> pq;
    priority_queue<ll, vll, greater<ll>> pq2;
    // sort(con.begin(), con.end());
    // con.erase(unique(con.begin(), con.end()), con.end());
    // ll ans=0;
    for(ll rep=0;rep<4*mxM;rep++){
        if(!stupid[rep]) continue;
        ll diff=rep-2*mxM;
        // cout<<"diff: "<<diff<<'\n';
        for(auto &tep:updt[rep]){
            auto [i, j]=getxy(tep);
            ll h=id3[v[j].F+u[i].F];
            slope[h]-=curs[tep];
            b[h]-=curb[tep];
            if(diff==v[j].S.F-u[i].S.S){
                // curs[tep]=1;
                // curb[tep]=-diff;
                // pq.push(h);
                // cout<<h<<" coming in\n";
            }
            else if(diff==min(v[j].S.S-u[i].S.S, v[j].S.F-u[i].S.F)){
                // curs[tep]=0;
                // curb[tep]=min(v[j].S.S-v[j].S.F, u[i].S.S-u[i].S.F);
            }
            else if(diff==max(v[j].S.S-u[i].S.S, v[j].S.F-u[i].S.F)){
            //     curs[tep]=-1;
            //     curb[tep]=min(v[j].S.S-v[j].S.F, u[i].S.S-u[i].S.F)+diff;
            }
            else{
                curs[tep]=0;
                curb[tep]=0;
                pq2.push(h);
                // cout<<h<<" going out\n";
            }
            slope[h]+=curs[tep];
            b[h]+=curb[tep];
        }
        while(!pq.empty() && !pq2.empty() && pq.top()==pq2.top()){
            pq.pop(); pq2.pop();
        }
        if(!pq.empty()){
            // cout<<pq.top()<<' '<<slope[pq.top()]<<' '<<b[pq.top()]<<' '<<slope[pq.top()]*diff+b[pq.top()]<<'\n';
            ans=max(ans, slope[pq.top()]*diff+b[pq.top()]);
        }
        for(auto &tep:updt[rep]){
            auto [i, j]=getxy(tep);
            ll h=id3[v[j].F+u[i].F];
            slope[h]-=curs[tep];
            b[h]-=curb[tep];
            if(diff==v[j].S.F-u[i].S.S){
                curs[tep]=1;
                curb[tep]=-diff;
                pq.push(h);
                // cout<<h<<" coming in\n";
            }
            else if(diff==max(v[j].S.S-u[i].S.S, v[j].S.F-u[i].S.F)){
                curs[tep]=-1;
                curb[tep]=min(v[j].S.S-v[j].S.F, u[i].S.S-u[i].S.F)+diff;
            }
            else if(diff==min(v[j].S.S-u[i].S.S, v[j].S.F-u[i].S.F)){
                curs[tep]=0;
                curb[tep]=min(v[j].S.S-v[j].S.F, u[i].S.S-u[i].S.F);
            }
            // else{
            //     curs[tep]=0;
            //     curb[tep]=0;
            //     pq2.push(h);
            //     cout<<h<<" going out\n";
            // }
            slope[h]+=curs[tep];
            b[h]+=curb[tep];
        }
        
        // ll diff=rep-2*mxM;
        // for(ll i=0;i<n;i++){
        //     u[i].S.F+=diff;
        //     u[i].S.S+=diff;
        // }
        // ans=max(ans, f());
        // for(ll i=0;i<n;i++){
        //     u[i].S.F-=diff;
        //     u[i].S.S-=diff;
        // }
    }

    return ans; 

    // return f();
    // return 4;
}