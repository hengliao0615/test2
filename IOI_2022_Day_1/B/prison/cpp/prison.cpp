#include "prison.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

namespace{
    ll x=52;
    const ll LOG=13;
}

vector<vector<int>> devise_strategy(int N) {
    vector<vll> re(x, vll(N+1));
    for(ll i=0;i<x;i++){
        ll bit=(i>>1)&1;
        re[i][0]=bit;
        bit^=1;
        if(i==0){
            for(ll j=1;j<=N;j++){
                ll val=(LOG-1)*4;
                val+=2;
                if(j&(1<<(LOG-1))){
                    val++;
                }
                re[i][j]=val;
            }
            continue;
        }
        ll len=i>>2;
        ll saw=i&1;
        for(ll j=1;j<=N;j++){
            if(bit==1){
                ll val=(len-1)*4;
                val+=2;
                if(j&(1<<(len-1))){
                    val++;
                }
                re[i][j]=val;
            }
            else{
                ll val=len*4;
                if((j>>len)&1){
                    if(saw){
                        val++;
                        re[i][j]=val;
                    }
                    else{
                        re[i][j]=-1;
                    }
                }
                else{
                    if(saw){
                        re[i][j]=-2;
                    }
                    else{
                        re[i][j]=val;
                    }
                }
            }
        }
    }
    return re;
}
