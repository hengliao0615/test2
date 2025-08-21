// #include "palindrome.h"
#include<bits/stdc++.h>
using namespace std;

#define F first
#define S second
#define pll pair<ll, ll>
#define vll vector<ll>
#define pb push_back

typedef int ll;

extern int count_pair(int, int, int);
extern int find_character(int, std::vector<int>);

int guess_palindromicity(int n) {
    // bool ans=true;
    vll test;
    if(n%2==1){
        for(ll i=0;i<n/2;i++){
            ll re=count_pair(i, n-i-1, n/2);
            if(re==0) return 0;
            if(re==1){
                test.pb(i);
                test.pb(n-i-1);
            }
        }
        if(find_character(n/2, test)==1){
            return 0;
        }
        return 1;
    }
    else{
        for(ll i=1;i<n/2;i++){
            ll re=count_pair(i, n-i-1, 0);
            if(re==0) return 0;
            if(re==1){
                test.pb(i);
                test.pb(n-i-1);
            }
        }
        if(test.empty()){
            return find_character(0, {n-1});
        }
        if(find_character(0, test)==1){
            return 0;
        }
        if(count_pair(0, n-1, test[0])==1 && count_pair(n-1, test[0], n-1-test[0])==1){
            return 1;
        }
        else{
            return 0;
        }
    }
}
