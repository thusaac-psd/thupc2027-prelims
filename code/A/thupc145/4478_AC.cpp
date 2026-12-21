#include<bits/stdc++.h>

#define int long long
#define fast() ios::sync_with_stdio(false); cin.tie(nullptr);

using namespace std;

const int N=500005;

int t;
string a,b;
int cnt[26];

signed main(){
    
    fast();
    
    cin>>t;
    
    string ans="";
    
    while(t--){
        cin>>a>>b;
        
        fill(cnt,cnt+26,0);
        
        for(char c:a){
            cnt[c-'a']^=1;
        }
        
        for(char c:b){
            cnt[c-'a']^=1;
        }
        
        bool ok=true;
        
        for(int i=0;i<26;i++){
            if(cnt[i]){
                ok=false;
                break;
            }
        }
        
        if(ok){
            ans+='1';
        }
        else{
            ans+='0';
        }
    }
    
    cout<<ans<<"\n";
    
    return 0;
}