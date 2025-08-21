#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pb push_back
#define vll vector<ll>
#define pll pair<ll, ll>

typedef long long ll;

void solve(){
    cout<<9<<'\n';
    for(ll p=1;p<=48;p++){
        cout<<p<<'\n';
        for(ll i=1;i<=48;i++){
            for(ll add=1;add<=16;add*=2){
                bool good=0;
                ll j=i;
                for(ll rep=0;rep<add;rep++){
                    if(j==p) good=1;
                    j++;
                    if(j>48) j-=48;
                }
                // for(ll j=i;j<i+add;j++){
                //     if(j==p) good=1;
                // }
                if(good){
                    cout<<"T ";
                }
                else{
                    cout<<"F ";
                }
                ll o=i+add;
                if(o>48) o-=48;
                cout<<o<<' ';
            }
            ll cur=i;
            bool g=0;
            ll j=i;
            for(ll rep=0;rep<16;rep++){
                if(j==p) g=1;
                j++;
                if(j>48) j-=48;
            }
            if(!g){
                for(ll rep=0;rep<16;rep++){
                    if(j==p) g=1;
                    j++;
                    if(j>48) j-=48;
                }
                if(g){
                    cur+=16;
                    if(cur>48) cur-=48;
                }
                else{
                    cur+=32;
                    if(cur>48) cur-=48;
                }
            }
            for(ll siz=8;siz>=1;siz/=2){
                j=i;
                g=0;
                for(ll rep=0;rep<siz;rep++){
                    if(j==p) g=1;
                    j++;
                    if(j>48) j-=48;
                }
                if(g){
                    cout<<"T ";
                }
                else{
                    cout<<"F ";
                }
                cout<<cur<<' ';
                ll tep2=cur;
                g=0;
                for(ll rep=0;rep<siz;rep++){
                    if(tep2==p) g=1;
                    tep2++;
                    if(tep2>48) tep2-=48; 
                }
                if(!g){
                    cur+=siz;
                    if(cur>48) cur-=48;
                }
            }
            cout<<'\n';
        }
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    solve();

    return 0;
}