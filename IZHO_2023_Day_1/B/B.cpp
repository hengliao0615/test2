#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

const ll mxN=1e6+5;

ll n;
vll adj1[mxN], adj2[mxN];
ll sz1[mxN], sz2[mxN];
ll timer;
ll id1[mxN], id2[mxN];
ll val1[mxN], val2[mxN];

void dfs1(ll cur, ll par){
    sz1[cur]=1;
    id1[cur]=timer;
    val1[timer]=cur;
    timer++;
    for(auto &chd:adj1[cur]){
        if(chd==par) continue;
        dfs1(chd, cur);
        sz1[cur]+=sz1[chd];
    }
}

void dfs2(ll cur, ll par){
    sz2[cur]=1;
    id2[cur]=timer;
    val2[timer]=cur;
    timer++;
    for(auto &chd:adj2[cur]){
        if(chd==par) continue;
        dfs2(chd, cur);
        sz2[cur]+=sz2[chd];
    }
}

void solve(){
    cin>>n;
    for(ll i=0;i<n-1;i++){
        ll u, v;
        cin>>u>>v;
        adj1[u].pb(v);
        adj1[v].pb(u);
    }
    for(ll i=0;i<n-1;i++){
        ll u, v;
        cin>>u>>v;
        adj2[u].pb(v);
        adj2[v].pb(u);
    }

    if(n<=2000){
        for(ll i=1;i<=n;i++){
            timer=0;
            dfs1(i, 0);
            timer=0;
            dfs2(i, 0);
            ll ans=0;
            for(ll j=1;j<=n;j++){
                if(sz1[j]>sz2[j]){
                    ans++;
                }
            }
            cout<<ans<<' ';
        }
        cout<<'\n';
    }
    else{
        ll root1, root2;
        for(ll i=1;i<=n;i++){
            if((ll) adj1[i].size()==1LL){
                root1=i;
            }
            if((ll) adj2[i].size()==1LL){
                root2=i;
            }
        }
        timer=0;
        dfs1(root1, 0);
        timer=0;
        dfs2(root2, 0);
        vll diff1(n+1), diff2(n+1);
        auto add1=[&](ll l, ll r, ll val){
            diff1[l]+=val;
            diff1[r+1]-=val;
        };
        auto add2=[&](ll l, ll r, ll val){
            diff2[l]+=val;
            diff2[r+1]-=val;
        };
        array<vll, 4> v;
        // cout<<"fuck1\n"; 
        // for(ll i=0;i<n;i++){
        //     cout<<val1[i]<<' ';
        // }
        // cout<<'\n';
        // cout<<"fuck2\n"; 
        // for(ll i=0;i<n;i++){
        //     cout<<val2[i]<<' ';
        // }
        // cout<<'\n';
        for(ll i=1;i<=n;i++){
            // cout<<"i: "<<i<<'\n';
            // cout<<id1[i]+1<<' '<<n-id1[i]<<'\n';
            ll tep1=min(id1[i]+1, n-id1[i]);
            // cout<<id2[i]+1<<' '<<n-id2[i]<<'\n';
            ll tep2=min(id2[i]+1, n-id2[i]);
            if(tep1<tep2){
                if(id1[i]+1>n-id1[i]){
                    add1(id1[i]+1, n-1, 1);
                    // cout<<"add1 "<<id1[i]+1<<' '<<n-1<<'\n';
                }
                else{
                    add1(0, id1[i]-1, 1);
                    // cout<<"add1 "<<0<<' '<<id1[i]-1<<'\n';
                }
            }
            else if(tep1==tep2){
                if(id1[i]+1==n-id1[i]) continue;
                if(id1[i]+1>n-id1[i] && id2[i]+1>n-id2[i]){
                    v[0].pb(id1[i]);
                }
                else if(id1[i]+1>n-id1[i]){
                    v[1].pb(id1[i]);
                }
                else if(id2[i]+1>n-id2[i]){
                    v[2].pb(id1[i]);
                }
                else{
                    v[3].pb(id1[i]);
                }
            }
            else{
                if(id2[i]+1<n-id2[i]){
                    add2(id2[i]+1, n-1, 1);
                    // cout<<"add2 "<<id2[i]+1<<' '<<n-1<<'\n';
                }
                else{
                    add2(0, id2[i]-1, 1);
                    // cout<<"add2 "<<0<<' '<<id2[i]-1<<'\n';
                    // cout<<"stupid\n";
                }
            }
        }
        vll ans(n+1);
        ans[val1[0]]+=diff1[0];
        ans[val2[0]]+=diff2[0];
        for(ll i=1;i<n;i++){
            diff1[i]+=diff1[i-1];
            diff2[i]+=diff2[i-1];
            ans[val1[i]]+=diff1[i];
            ans[val2[i]]+=diff2[i];
        }
        
        {
            sort(v[0].begin(), v[0].end());
            ll pt=0;
            for(ll i=0;i<n;i++){
                while(pt<v[0].size() && v[0][pt]<=i){
                    pt++;
                }
                ll n1=val1[i];
                if(id2[n1]<i){
                    ans[n1]+=pt;
                }
                ll n2=val2[i];
                if(id1[n2]>i){
                    ans[n2]-=pt;
                }
            }
        }
        {
            sort(v[1].begin(), v[1].end());
            ll pt=0;
            for(ll i=0;i<n;i++){
                // cout<<"i: "<<i<<'\n';
                while(pt<v[1].size() && v[1][pt]<=i){
                    pt++;
                }
                ll n1=val1[i];
                if(n-id2[n1]-1<i){
                    ans[n1]+=pt;
                    // cout<<"adding "<<n1<<' '<<pt<<'\n';
                }
                ll n2=val2[n-i-1];
                if(id1[n2]>i){
                    ans[n2]-=pt;
                    // cout<<"adding "<<n2<<' '<<-pt<<'\n';
                }
            }
        }
        {
            sort(v[2].begin(), v[2].end(), greater<ll>());
            ll pt=0;
            for(ll i=n-1;i>=0;i--){
                while(pt<v[2].size() && v[2][pt]>=i){
                    pt++;
                }
                ll n1=val1[i];
                if(id2[n1]<n-i-1){
                    ans[n1]+=pt;
                }
                ll n2=val2[n-i-1];
                if(n-id1[n2]-1>n-i-1){
                    ans[n2]-=pt;
                }
            }
        }
        {
            sort(v[3].begin(), v[3].end(), greater<ll>());
            ll pt=0;
            for(ll i=n-1;i>=0;i--){
                while(pt<v[3].size() && v[3][pt]>=i){
                    pt++;
                }
                ll n1=val1[i];
                if(id2[n1]>i){
                    ans[n1]+=pt;
                }
                ll n2=val2[i];
                if(id1[n2]<i){
                    ans[n2]-=pt;
                }
            }
        }
            
        
        for(ll i=1;i<=n;i++){
            cout<<ans[i]<<' ';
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