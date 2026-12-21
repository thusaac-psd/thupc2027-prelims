#include<bits/stdc++.h>
using namespace std;
const int M=2e6+5,N=15;
int T,n,m;
int cnt1[100],cnt2[100];
char a[N],b[N];
signed main(){
    scanf("%lld",&T);
    while(T--){
        scanf("%s%s",a+1,b+1);
        n=strlen(a+1),m=strlen(b+1);
        for(int i=1;i<=n;i++) cnt1[a[i]-'a']++;
        for(int i=1;i<=m;i++) cnt2[b[i]-'a']++;
        bool fl=0;
        for(int i=0;i<26;i++){
            if(cnt1[i]%2!=cnt2[i]%2) fl=1;
            cnt1[i]=cnt2[i]=0;
        }
        if(!fl) printf("1");
        else printf("0");
    }
    return 0;
}