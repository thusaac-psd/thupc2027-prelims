#include<cstdio>
#include<algorithm>
#include<cstring>
using namespace std;
const int N=5000001;
int m,n,h[N];
char a[N],b[N];
int main()
{
    int T;
    scanf("%d",&T);
    while(T--)
    {
        scanf("%s%s",a+1,b+1);
        m=strlen(a+1);
        n=strlen(b+1);
        for(int i='a';i<='z';++i) h[i]=0;
        for(int i=1;i<=m;++i) ++h[a[i]];
        for(int i=1;i<=n;++i) --h[b[i]];
        int u=1;
        for(int i='a';i<='z';++i)
        {
            if(h[i]%2!=0) u=0;
        }
        printf("%d",u);
    }
    return 0;
}