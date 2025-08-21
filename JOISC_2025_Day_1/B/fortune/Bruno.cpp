#include "Bruno.h"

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

int Bruno(int n, int l, std::vector<int> c) { 
    ll lef=0, rig=n;
    // ll re=0;
    for(ll i=l-1;i>=0;i--){
        // re+=c[i];
        // cout<<c[i]<<' ';
        ll mid=(lef+rig)/2;
        if(c[i]==1){
            lef=mid+1;
        }
        else{
            rig=mid;
        }
    }
    // cout<<'\n';
    // assert(lef==rig);
    if(c[0]==0)
        return lef;
    else 
        return rig;
}