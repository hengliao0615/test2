#include "grid_encoding.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

void send(vector<vector<int>> a){
    ll n=a.size();
    bool same=1;
    for(ll j=0;j<n;j++){
        for(ll i=1;i<n;i++){
            if(a[i][j]!=a[i-1][j]){
                same=0;
                break;
            }
        }
    }
    if(same){
        for(ll j=0;j<n;j++){
            select(j, j);
        }
        return;
    }
    for(ll j=0;j<n;j++){
        ll lst=-1;
        for(ll i=0;i<n;i++){
            if(a[i][j]==1) lst=i;
        }
        if(j<n-1){
            select(j, j);
            select(j+1, j);
            if(j+1<=lst && lst+1<n){
                select(lst+1, j);
            }
            else if(j>lst && lst!=-1){
                select(lst, j);
            }
        }
        else{
            if(lst==-1){
                select(0, j);
            }
            else{
                select(lst, j);
                if(lst+1<n) select(lst+1, j);
            }
        }
        
    }
}

void dfs(ll cur, vector<vll> &adj, vector<bool> &visited, vector<ll> &re){
    if(visited[cur]) return;
    visited[cur]=1;
    re.pb(cur);
    for(auto &it:adj[cur]){
        dfs(it, adj, visited, re);
    }
}


vector<vector<int>> reconstruct(vector<vector<int>> b){
    ll n=b.size();
    // cout<<"input:\n";
    // for(ll i=0;i<n;i++){
    //     for(ll j=0;j<n;j++){
    //         cout<<b[i][j]<<' ';
    //     }
    //     cout<<'\n';
    // }
    bool good=1;
    for(ll j=0;j<n;j++){
        ll cnt=0;
        for(ll i=0;i<n;i++){
            if(b[i][j]!=-1) cnt++;
        }
        if(cnt>1) good=0;
    }
    if(good){
        for(ll j=0;j<n;j++){
            ll cur=-1;
            for(ll i=0;i<n;i++){
                if(b[i][j]!=-1){
                    cur=b[i][j];
                }
            }
            for(ll i=0;i<n;i++){
                b[i][j]=cur;
            }
        }
        return b;
    }
    vector<vll> adj(n);
    vector<vector<bool>> big(n, vector<bool>(n, 0));
    vll s(n);
    vector<bool> dumb(n);
    vector<bool> dumb2(n);
    for(ll j=0;j<n;j++){
        vll tep;
        for(ll i=0;i<n;i++){
            if(b[i][j]!=-1){
                tep.pb(i);
            }
        }
        ll cnt=tep.size(), cnt0=0, cnt1=0;
        for(ll i=0;i<cnt;i++){
            if(b[tep[i]][j]==0) cnt0++;
            else cnt1++;
        }
        if(cnt==1){
            if(b[tep[0]][j]==1) s[j]=tep[0];
            else s[j]=-1;
        }
        else if(cnt==2){
            adj[tep[0]].pb(tep[1]);
            adj[tep[1]].pb(tep[0]);
            if(cnt0==1 && cnt1==1){
                if(b[tep[0]][j]==0){
                    s[j]=tep[1];
                    big[tep[0]][tep[1]]=1;
                }
                else{
                    s[j]=tep[0];
                    big[tep[1]][tep[0]]=1;
                }
            }
            else if(cnt0==2){
                s[j]=-1;
            }
            else{
                dumb2[j]=1;
            }
        }
        else{
            assert(cnt==3);
            if(cnt0==2){
                if(b[tep[0]][j]==1){
                    big[tep[1]][tep[0]]=1;
                    s[j]=tep[0];
                    adj[tep[1]].pb(tep[2]);
                    adj[tep[2]].pb(tep[1]);
                }
                else if(b[tep[1]][j]==1){
                    big[tep[0]][tep[1]]=1;
                    s[j]=tep[1];
                    adj[tep[0]].pb(tep[2]);
                    adj[tep[2]].pb(tep[0]);
                }
                else if(b[tep[2]][j]==1){
                    big[tep[0]][tep[2]]=1;
                    s[j]=tep[2];
                    adj[tep[1]].pb(tep[0]);
                    adj[tep[0]].pb(tep[1]);
                }
            }
            else{
                if(b[tep[0]][j]==0){
                    big[tep[0]][tep[1]]=1;
                    s[j]=tep[0];
                    dumb[j]=1;
                    adj[tep[1]].pb(tep[2]);
                    adj[tep[2]].pb(tep[1]);
                }
                else if(b[tep[1]][j]==0){
                    big[tep[1]][tep[0]]=1;
                    s[j]=tep[1];
                    dumb[j]=1;
                    adj[tep[0]].pb(tep[2]);
                    adj[tep[2]].pb(tep[0]);
                }
                else if(b[tep[2]][j]==0){
                    big[tep[2]][tep[0]]=1;
                    s[j]=tep[2];
                    dumb[j]=1;
                    adj[tep[1]].pb(tep[0]);
                    adj[tep[0]].pb(tep[1]);
                }
            }
        }
    }
    for(ll i=0;i<n;i++){
        sort(adj[i].begin(), adj[i].end());
        adj[i].erase(unique(adj[i].begin(), adj[i].end()), adj[i].end());
    }
    // cout<<"adj:\n";
    // for(ll i=0;i<n;i++){
    //     cout<<"i = "<<i<<'\n';
    //     for(auto &it:adj[i]){
    //         cout<<it<<' ';
    //     }
    //     cout<<'\n';
    // }
    // for(ll i=0;i<n;i++){
    //     for(ll j=0;j<n;j++){
    //         cout<<big[i][j]<<' ';
    //     }
    //     cout<<'\n';
    // }
    ll root1=-1, root2=-1;
    for(ll i=0;i<n;i++){
        if(adj[i].size()==1){
            if(root1==-1){
                root1=i;
            }
            else{
                root2=i;
            }
        }
    }
    vll re;
    vector<bool> visited(n, 0);
    dfs(root1, adj, visited, re);
    good=1;
    for(ll i=0;i<n;i++){
        for(ll j=i+1;j<n;j++){
            if(big[re[i]][re[j]]){
                good=0;
                break;
            }
        }
    }
    if(!good){
        for(ll i=0;i<n;i++) visited[i]=0;
        re.clear();
        dfs(root2, adj, visited, re);
    }
    // cout<<"re: \n";
    // for(auto &it:re){
    //     cout<<it<<' ';
    // }
    // cout<<'\n';
    vll pre(n, -1);
    for(ll i=n-1;i>=1;i--){
        pre[re[i]]=re[i-1];
    }
    for(ll j=0;j<n;j++){
        ll cur=s[j];
        if(dumb[j]) cur=pre[cur];
        if(dumb2[j]) cur=re[n-1];
        // cout<<s[j]<<' ';
        // assert(cur!=-1);
        while(cur!=-1){
            b[cur][j]=1;
            cur=pre[cur];
        }
        for(ll i=0;i<n;i++){
            if(b[i][j]==-1){
                b[i][j]=0;
            }
        }
    }
    // cout<<'\n';
    return b;
}
