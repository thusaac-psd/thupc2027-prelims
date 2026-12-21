#include<bits/stdc++.h>
using namespace std;
char s[1000005],t[1000005];
int cnt1[105],cnt2[105];
int ans[1000005];
int main(){
    int T,_=0;
    scanf("%d",&T);
    while(T--){
        int n,m;
        scanf("%s",s+1);
        scanf("%s",t+1);
        n=strlen(s+1);
        m=strlen(t+1);
        for(int i=1;i<=n;++i){
            cnt1[s[i]-'a'+1]++;
        }
        for(int i=1;i<=m;++i){
            cnt2[t[i]-'a'+1]++;
        }
        for(int i=1;i<=26;++i)cnt1[i]%=2;
        for(int i=1;i<=26;++i)cnt2[i]%=2;
        int bz=1;
        for(int i=1;i<=26;++i){
            if(cnt1[i]!=cnt2[i])bz=0;
        }
        for(int i=1;i<=26;++i){
            cnt1[i]=cnt2[i]=0;
        }
        ans[++_]=bz;
    }
    for(int i=1;i<=_;++i)printf("%d",ans[i]);
    return 0;
}