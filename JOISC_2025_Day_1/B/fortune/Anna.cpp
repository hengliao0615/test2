#include "Anna.h"

#include<bits/stdc++.h>
using namespace std;

#define F firsst
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef int ll;

namespace {
// グローバル変数と内部関数は無名名前空間内で宣言すること
// All global variables and internal functions should be declared in an unnamed namespace
int variable_example = 0;
int function_example(void) { return 0; }
}  // namespace

void Anna(int N) {
    // cout<<"_______\n";
    ll cnt=0;
    ll lef=0, rig=N;
    ll re=-1;
    for(ll i=0;i<=N;i++){
        ll cur=DrawCard(re);
        // re=0;
        if(cur==-1) break;
        cnt+=cur;
        ll mid=(lef+rig)/2;
        if(cnt>mid){
            lef=mid+1;
            re=0;
        }
        else if(cnt+N-i-1<=mid){
            rig=mid;
            re=0;
        }
        else{
            re=-1;
        }
        // cout<<cur<<' '<<lef<<' '<<rig<<'\n';
    }
}