#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef long long ll;

void solve(){
    ll n;
    cin>>n;
    ll len=1;
    while((len+1)*len/2<n){
        len++;
    }
    ll done=0;
    for(ll i=1;i<=len;i++){
        while(true){
            ll con=max(done-i+1, 0LL);
            if(con+(len-i)*(len-i+1)/2>=n){
                n-=con;
                break;
            }
            else{
                cout<<")";
                done++;
            }
        }
        cout<<"(";
    }
    cout<<'\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}