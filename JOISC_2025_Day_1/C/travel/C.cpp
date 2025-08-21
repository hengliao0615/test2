#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=3e5+5;
const ll LOG=20;

ll h, w, l, q;
vector<vll> a;
ll sx[mxN], sy[mxN], ex[mxN], ey[mxN];
ll up[mxN][LOG];
bool done[mxN];

ll dsu1[mxN];
ll mx[mxN];
ll mxidx[mxN];
vector<pll> v;
vll con;
ll lef[mxN], rig[mxN], mid[mxN];
vll qry[mxN];
ll need[mxN];

ll dx[4]={-1, 1, 0, 0};
ll dy[4]={0, 0, 1, -1};

bool inside(ll xx, ll yy){
    return xx>=0 && xx<h && yy>=0 && yy<w;
}

ll id(ll tar){
    return lower_bound(con.begin(), con.end(), tar)-con.begin();
}

ll getid(ll xx, ll yy){
    return xx*w+yy;
}

pll getpos(ll tar){
    pll re={tar/w, tar%w};
    return re;
}

ll find_set(ll tar){
    if(dsu1[tar]<0) return tar;
    return dsu1[tar]=find_set(dsu1[tar]);
}

void unite(ll aa, ll bb){
    ll f=find_set(aa);
    ll s=find_set(bb);
    if(abs(dsu1[f])<abs(dsu1[s])) swap(f, s);
    dsu1[f]+=dsu1[s];
    dsu1[s]=f;
    if(mx[s]>mx[f]){
        mx[f]=mx[s];
        mxidx[f]=mxidx[s];
    }
}


void solve(){
    cin>>h>>w>>l;
    a=vector<vll> (h, vll(w));
    for(ll i=0;i<h;i++){
        for(ll j=0;j<w;j++){
            cin>>a[i][j];
        }
    }
    cin>>q;
    for(ll j=0;j<q;j++){
        cin>>sx[j]>>sy[j]>>ex[j]>>ey[j];
        sx[j]--; sy[j]--;
        ex[j]--; ey[j]--;
    }
    for(ll i=0;i<h;i++){
        for(ll j=0;j<w;j++){
            v.pb({a[i][j], getid(i, j)});
            con.pb(a[i][j]);
        }
    }
    sort(v.begin(), v.end());
    sort(con.begin(), con.end());
    con.erase(unique(con.begin(), con.end()), con.end());
    for(ll i=0;i<h;i++){
        for(ll j=0;j<w;j++){
            dsu1[getid(i, j)]=-1;
            mx[getid(i, j)]=a[i][j];
            mxidx[getid(i, j)]=getid(i, j);
            done[getid(i, j)]=0;
        }
    }
    ll pt1=0, pt2=0;
    for(auto &it:con){
        while(pt2<h*w && v[pt2].F+l<it){
            ll cur=v[pt2].S;
            up[cur][0]=mxidx[find_set(cur)];
            pt2++;
        }
        while(pt1<h*w && v[pt1].F<=it){
            pll p=getpos(v[pt1].S);
            ll xx=p.F;
            ll yy=p.S;
            done[v[pt1].S]=1;
            for(ll i=0;i<4;i++){
                ll nx=xx+dx[i];
                ll ny=yy+dy[i];
                if(inside(nx, ny) && done[getid(nx, ny)]){
                    // assert(find_set(v[pt1].S)!=find_set(getid(nx, ny)));
                    if(find_set(v[pt1].S)!=find_set(getid(nx, ny))){
                        unite(v[pt1].S, getid(nx, ny));
                    }
                    
                }
            }
            pt1++;
        }
    }
    while(pt2<h*w){
        ll cur=v[pt2].S;
        up[cur][0]=mxidx[find_set(cur)];
        pt2++;
    }
    // for(ll i=0;i<h;i++){
    //     for(ll j=0;j<w;j++){
    //         pll p=getpos(up[getid(i, j)][0]);
    //         cout<<p.F<<' '<<p.S<<"    ";
    //     }
    //     cout<<'\n';
    // }
    for(ll j=1;j<LOG;j++){
        for(ll i=0;i<h*w;i++){
            up[i][j]=up[up[i][j-1]][j-1];
        }
    }
    for(ll rep=0;rep<q;rep++){
        lef[rep]=0;
        rig[rep]=con.size()-1;
        need[rep]=-1;
    }
    while(true){
        bool good=1;
        for(ll i=0;i<(ll) con.size();i++){
            qry[i].clear();
        }
        for(ll i=0;i<q;i++){
            if(lef[i]<=rig[i]){
                good=0;
                mid[i]=(lef[i]+rig[i])/2;
                qry[mid[i]].pb(i);
            }
        }

        if(good) break;
        
        for(ll i=0;i<h;i++){
            for(ll j=0;j<w;j++){
                dsu1[getid(i, j)]=-1;
                mx[getid(i, j)]=a[i][j];
                mxidx[getid(i, j)]=getid(i, j);
                done[getid(i, j)]=0;
            }
        }
        pt1=0;
        for(ll i=0;i<(ll) con.size();i++){
            ll it=con[i];
           
            while(pt1<h*w && v[pt1].F<=it){
                pll p=getpos(v[pt1].S);
                ll xx=p.F;
                ll yy=p.S;
                done[v[pt1].S]=1;
                // cout<<"dealing "<<xx<<' '<<yy<<'\n';
                for(ll i=0;i<4;i++){
                    ll nx=xx+dx[i];
                    ll ny=yy+dy[i];
                    if(inside(nx, ny) && done[getid(nx, ny)]){
                        // assert(find_set(v[pt1].S)!=find_set(getid(nx, ny)));
                        if(find_set(v[pt1].S)!=find_set(getid(nx, ny))){
                            unite(v[pt1].S, getid(nx, ny));
                            // cout<<"uniting "<<xx<<' '<<yy<<"   "<<nx<<' '<<ny<<'\n';
                        }
                        
                    }
                }
                pt1++;
            }
            for(auto &idx:qry[i]){
                if(find_set(getid(sx[idx], sy[idx]))==find_set(getid(ex[idx], ey[idx]))){
                    need[idx]=con[i];
                    rig[idx]=i-1;
                }
                else{
                    lef[idx]=i+1;
                }
            }
        }
    }
    for(ll rep=0;rep<q;rep++){
        // cout<<need<<'\n';
        // cout<<"need: "<<need[rep]<<'\n';
        ll cur=getid(sx[rep], sy[rep]);
        ll tep=up[cur][LOG-1];
        pll tepp=getpos(tep);
        ll x=tepp.F;
        ll y=tepp.S;
        if(a[x][y]<need[rep]){
            cout<<-1<<'\n';
            continue;
        }
        ll ans=0;
        for(ll i=LOG-1;i>=0;i--){
            ll nxt=up[cur][i];
            pll p=getpos(nxt);
            ll xx=p.F;
            ll yy=p.S;
            if(a[xx][yy]<need[rep]){
                cur=getid(xx, yy);
                ans+=(1LL<<i);
            }
        }
        cout<<ans+1<<'\n';
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}