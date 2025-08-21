#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

const ll mxN=8;

int add_not(int X);
int add_and(int X, int Y);
int add_or(int X, int Y);
int add_xor(int X, int Y);
int add_lshift(int X, int D);
int add_rshift(int X, int D);

void construct_logic(const std::string &s, int k) {
    ll len=s.length();
    // ll re=-1;
    ll ini=0;
    ll ini2=add_not(ini);
    vector<array<ll, 2>> dick(mxN);
    dick[0][0]=ini2;
    dick[0][1]=ini;
    for(ll i=1;i<2;i++){
        dick[i][0]=add_lshift(ini2, i);
        dick[i][1]=add_lshift(ini, i);
    }
    vll dumb2((1<<2));
    vll dumb22((1<<2));
    for(ll mask=0;mask<(1<<2);mask++){
        dumb2[mask]=ini;
        if((mask&1)==0){
            dumb2[mask]=ini2;
        }
        for(ll i=1;i<2;i++){
            if((mask&(1<<i))!=0){
                dumb2[mask]=add_and(dumb2[mask], dick[i][1]);
            }
            else{
                dumb2[mask]=add_and(dumb2[mask], dick[i][0]);
            }
        }
        dumb22[mask]=add_lshift(dumb2[mask], 2);
    }
    vll dumb4((1<<4));
    vll dumb44((1<<4));
    for(ll mask=0;mask<(1<<4);mask++){
        // dumb4[mask]=ini;
        // if((mask&1)==0){
        //     dumb4[mask]=ini2;
        // }
        ll tep4=(mask>>2);
        ll tep5=mask-(tep4<<2);
        ll tep6=dumb22[tep4];
        dumb4[mask]=add_and(dumb2[tep5], tep6);
        dumb44[mask]=add_lshift(dumb4[mask], 4);
    }
    vll dumb((1<<mxN));
    for(ll mask=0;mask<(1<<mxN);mask++){
        // dumb4[mask]=ini;
        // if((mask&1)==0){
        //     dumb4[mask]=ini2;
        // }
        ll tep4=(mask>>4);
        ll tep6=dumb44[tep4];
        ll tep5=mask-(tep4<<4);
        dumb[mask]=add_and(dumb4[tep5], tep6);
    }
    // ll pre=ini;
    // if(s[0]=='0'){
    //     pre=ini2;
    // }
    // for(ll rep=1;rep<len;rep++){
    //     ll curini=ini;
    //     if(s[rep]=='0'){
    //         curini=ini2;
    //     }
    //     ll tep=add_lshift(curini, rep);
    //     pre=add_and(pre, tep);
    // }
    ll pre=ini;
    if(s[0]=='0') pre=ini2;
    // ll cur=0;
    ll pt=1;
    if(len<8){
        while(pt<len){
            ll tep3;
            if(s[pt]=='1') tep3=add_lshift(ini, pt);
            else tep3=add_lshift(ini2, pt);
            pre=add_and(pre, tep3);
            pt++;
        }
    }
    else{
        if(len>=mxN+1){
            ll rnd=(len-1)/mxN;
            for(ll rep=0;rep<rnd;rep++){
                ll cur=0;
                for(ll rep2=0;rep2<mxN;rep2++){
                    if(s[pt]=='1'){
                        cur|=(1<<rep2);
                    }
                    pt++;
                }
                ll tep3=add_lshift(dumb[cur], rep*mxN+1);
                pre=add_and(pre, tep3);
            }
        }
        ll cur=0;
        pt=len-mxN;
        for(ll rep2=0;rep2<mxN;rep2++){
            if(s[pt]=='1'){
                cur|=(1<<rep2);
            }
            pt++;
        }
        ll tep3=add_lshift(dumb[cur], len-mxN);
        pre=add_and(pre, tep3);
    }
    
    // while(pt<(ll) s.length()){
    //     ll tep3;
    //     if(s[pt]=='1') tep3=add_lshift(ini, pt);
    //     else tep3=add_lshift(ini2, pt);
    //     pre=add_and(pre, tep3);
    //     pt++;
    // }

    ll ans=-1;
    // ll sum=0;
    // if(k&1){
    //     ans=pre;
    //     sum++;
    // }
    ll mx=31-__builtin_clz(k);
    
    for(ll i=1;i<=mx;i++){
        ll tep=add_lshift(pre, (1<<(i-1))*len);
        pre=add_and(pre, tep);
        // if(k&(1<<i)){
        //     if(ans==-1){
        //         ans=pre;
        //     }
        //     else{
        //         ll tep2=add_lshift(pre, sum*len);
        //         ans=add_and(ans, tep2);
        //     }
        //     sum+=(1<<i);
        // }
    }
    ll tep2=add_lshift(pre, (k-(1<<mx))*len);
    ans=add_and(pre, tep2);
}