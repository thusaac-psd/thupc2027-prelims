#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int t=0,f=1; char ch=getchar();
    while(ch>'9'||ch<'0')f=(ch=='-'?-1:1),ch=getchar();
    while(ch<='9'&&ch>='0')t=(t<<3)+(t<<1)+ch-'0',ch=getchar();
    return t*f;
}
//const int N=
int T,vis[30];
string s,s2;
bool check(){
    for(int i=1;i<=26;i++){
        if(vis[i]%2)return 0;
    }
    return 1;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
    cin>>T;
    while(T--){
        cin>>s>>s2;
        memset(vis,0,sizeof(vis));
        for(int i=0;i<s.size();i++)vis[s[i]-'a'+1]++;
        for(int i=0;i<s2.size();i++)vis[s2[i]-'a'+1]++;
        cout<<check();
    }
	return 0;
}