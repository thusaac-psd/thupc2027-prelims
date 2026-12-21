#include<bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
using ll=long long;
using ull=unsigned long long;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin>>t;
    while(t--){
        string a,b;
        cin>>a>>b;
        array<int,26>cnta{0},cntb{0};
        for(auto i:a){
            cnta[i-'a']^=1;
        }
        for(auto i:b){
            cntb[i-'a']^=1;
        }
        for(int i=0;i<26;i++){
            if(cnta[i]!=cntb[i]){
                cout<<0;
                goto end;
            }
        }
        cout<<1;
        end:;
    }
    return 0;
}