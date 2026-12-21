#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int n;
char c[N];
int read()
{
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}
vector<int> ans;
void solve()
{
    ans.clear();
    n=read();
    scanf("%s",c+1);
    int pos=0;
    if(c[1]==c[2]) pos=2;
    if(c[n]==c[n-1]) pos=n;
    for(int i=3;i<=n;i++)
    {
        if(c[i]==c[i-1]&&c[i-1]==c[i-2]) pos=i;
    }
    if(!pos) return printf("-1\n"),void();
    if(c[pos]=='1') 
    {
        for(int i=2;i<=n;i+=3)
        {
            ans.push_back(i);
        }
        for(int i=1;i<=n;i++)
        {
            if(c[i]=='0') c[i]='1';
            else c[i]='0';
        }
    }
    for(int i=1;i<pos;i++)
    {
        if(c[i]=='1')
        {
            int k=i;
            while(c[k]=='1'&&k-i<4) k++;
            int len=k-i;
            if(len>=3)
            {
                ans.push_back(i+1);
                i+=2;
            }
            else if(len==2)
            {
                ans.push_back(i+1);
                ans.push_back(i+3);
                ans.push_back(i+3);
                i+=len-1;
            }
            else
            {
                ans.push_back(i+1);
                ans.push_back(i+2);
            }
        }
    }
    
    for(int i=n;i>pos;i--)
    {
        if(c[i]=='1')
        {
            int k=i;
            while(c[k]=='1'&&i-k<4) k--;
            int len=i-k;
            if(len>=3)
            {
                ans.push_back(i-1);
                i-=2;
            }
            else if(len==2)
            {
                ans.push_back(i-1);
                ans.push_back(i-3);
                ans.push_back(i-3);
                i-=len-1;
            }
            else
            {
                ans.push_back(i-1);
                ans.push_back(i-2);
            }
        }
    }
    printf("%d\n",ans.size());
    for(auto x:ans) printf("%d ",x);
    putchar('\n');
}
int main()
{
    int T=read();
    while(T--) solve();
    return 0;
}