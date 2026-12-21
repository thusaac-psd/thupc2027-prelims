#include<bits/stdc++.h>
int Tc;
using namespace std;
char a[1000005],b[1000005];
int cnt[26];
int main(){
    scanf("%d",&Tc);
    while(Tc--){
        scanf("%s",a+1);
        scanf("%s",b+1);
        for(int i=0;i<26;i++)cnt[i]=0;
        int la=strlen(a+1),lb=strlen(b+1);
        for(int i=1;i<=la;i++)cnt[a[i]-'a']^=1;
        for(int i=1;i<=lb;i++)cnt[b[i]-'a']^=1;
        int fl=0;
        for(int i=0;i<26;i++)fl|=cnt[i];
        if(!fl)printf("1");
        else printf("0");
    }
    return 0;
}