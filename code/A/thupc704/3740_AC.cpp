#include<bits/stdc++.h>
using namespace std;
int T;
string a,b;
int ans[2000010];
int tot;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--){
        cin>>a>>b;
        int flaga=0,flagb=0;
        for(int i=0;i<a.size();i++){
            int def=a[i]-'a';
            flaga=flaga^(1<<def);
        }
        for(int i=0;i<b.size();i++){
            int def=b[i]-'a';
            flagb=flagb^(1<<def);
        }
        if(flaga==flagb){
            ans[++tot]=1;
        }else{
            ans[++tot]=0;
        }
    }
    for(int i=1;i<=tot;i++){
        cout<<ans[i];
    }
    return 0;
}