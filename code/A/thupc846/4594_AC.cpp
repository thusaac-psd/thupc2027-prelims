#include<bits/stdc++.h>
using namespace std;
int fa[26],fb[26];
string s,sl;
bool vis;
int main() {
    int n;
    cin>>n;
    for(int i=1;i<=n;i++){
        for(int i=0;i<=25;i++){
            fa[i]=0;
            fb[i]=0;
        }
        vis=1;
        cin>>s>>sl;
        if((s.size()-sl.size())%2){
            cout<<0;
            continue;
        }
        for(int i=0;i<s.size();i++){
            fa[s[i]-'a']++;
        }
        for(int i=0;i<sl.size();i++){
            fb[sl[i]-'a']++;
        }
        for(int i=0;i<=25;i++){
            if((fa[i]-fb[i])%2) {
                vis=0;
                break;
            }
        }
        if(!vis)cout<<0;
        else cout<<1;
        
    }
    
    return 0;
}
