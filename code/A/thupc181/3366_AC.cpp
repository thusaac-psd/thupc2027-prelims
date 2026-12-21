#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
    int t;
    cin >> t;
    while(t--){
        string x,y;
        cin >> x >> y;
        vector<int>c1(30,0);
        vector<int>c2(30,0);
        for(int i = 0;i<x.size();i++){
            c1[x[i]-'a']++;
        }
        for(int i = 0;i<y.size();i++){
            c2[y[i]-'a']++;
        }
        bool f = 1;
        for(int i = 0;i<26;i++){
            if((c1[i]-c2[i])%2!=0){
                f=0;
            }
        }
        cout << f;
    }
    return 0;
}