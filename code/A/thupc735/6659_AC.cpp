#include<bits/stdc++.h>
using namespace std;

int t,ca[26],cb[26];

string a,b,ans;

bool ok;

inline long long read();
inline void write(long long x);
inline void endl();
inline void kg();

int main()
{
//	freopen("","r",stdin);
//	freopen("","w",stdout);

	t=read();
	while(t--)
	{
		cin>>a>>b;
		memset(ca,0,sizeof ca);
		memset(cb,0,sizeof cb);
		for(char c:a)
		{
			ca[c-'a']^=1;
		}
		for(char c:b)
		{
			cb[c-'a']^=1;
		}
		ok=true;
		for(int i=0;i<26;i++)
		{
			if(ca[i]!=cb[i])
			{
				ok=false;
				break;
			}
		}
		ans+=(ok?'1':'0');
	}
	for(char c:ans)
	{
		putchar(c);
	}
	endl();
	return 0;
}
inline long long read()
{
    long long x=0;
    bool f=false;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')f=true;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')
    {
        x=(x<<1)+(x<<3)+(ch^48);
        ch=getchar();
    }
    return f?-x:x;
}
inline void write(long long x)
{
    if(x==0)
    {
        putchar('0');
        return;
    }
    if(x<0)
    {
        putchar('-');
        x=-x;
    }
    char buf[21];
    int idx=0;
    while(x>0)
    {
        buf[idx++]=x%10+'0';
        x/=10;
    }
    for(int i=idx-1;i>=0;i--)
    {
        putchar(buf[i]);
    }
}
inline void endl()
{
    putchar('\n');
}
inline void kg()
{
    putchar(' ');
}