#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
int t;
string a,b;
int cnta[30],cntb[30];
int check()
{
    for(int i=1;i<=26;i++) if((cnta[i]-cntb[i]+2000000)%2!=0) return 0;
    return 1;
}
int main()
{
    scanf("%d",&t);
    while(t--)
    {
        cin>>a>>b;
        for(int i=1;i<=26;i++) cnta[i]=0;
        for(int i=1;i<=26;i++) cntb[i]=0;
        for(int i=0;i<a.length();i++) cnta[a[i]-'a'+1]++;
        for(int i=0;i<b.length();i++) cntb[b[i]-'a'+1]++;
        printf("%d",check());
    }
    return 0;
}