#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int main(){
    vll tep(5000);
    for(ll i=0;i<5000;i++){
        tep[i]=i+1;
    }
    shuffle(tep.begin(), tep.end(), rng);
    for(ll i=0;i<4999;i++){
        cout<<tep[i]<<", ";
    }
    cout<<tep[4999]<<"};";
    cout<<'\n';
}