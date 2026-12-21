#include<bits/stdc++.h>
using namespace std;
long long read()
{
    long long x=0;
    short f=1;
    char c=getchar();
    while(c<'0'||c>'9')
    {
        if(c=='-')
        {
            f*=-1;
        }
        c=getchar();
    }
    while(c>='0'&&c<='9')
    {
        x=x*10+c-'0';
        c=getchar();
    }
    return x*f;
}
void wit(long long x)
{
    if(x==0)
    {
        return ;
    }
    wit(x/10);
    putchar(x%10+'0');
    return ;
}
void write(long long x,bool edl)
{
    if(x<=0)
    {
        if(x==0)
        {
            putchar('0');
        }else{
            putchar('-');
            wit(x*(-1));
        }
    }else{
        wit(x);
    }
    if(edl)
    {
        putchar('\n');
    }else{
        putchar(' ');
    }
    return ;
}
void test(bool ext)
{
    puts("TEST");
    if(ext)
    {
        exit(0);
    }
    return ;
}
int cnt1[30],cnt2[30];
char getachar()
{
    char c=getchar();
    while(!(c>='a'&&c<='z'||c=='\n'||c=='\r'||c==EOF))
    {
        c=getchar();
    }
    return c;
}
int main()
{
    //freopen(".in","r",stdin);
    //freopen(".out","w",stdout);
    char c;
    bool brk;
    int t=read();
    for(int i1=1;i1<=t;i1++)
    {
        for(int i=0;i<26;i++)
        {
            cnt1[i]=0;
            cnt2[i]=0;
        }
        c=getachar();
        while(c!='\n'&&c!='\r'&&c!=EOF)
        {
            cnt1[c-'a']++;
            c=getachar();
        }
        c=getachar();
        while(c!='\n'&&c!='\r'&&c!=EOF)
        {
            cnt2[c-'a']++;
            c=getachar();
        }
        brk=false;
        for(int i=0;i<26;i++)
        {
            if((cnt1[i] & 1)!=(cnt2[i] & 1))
            {
                brk=true;
            }
        }
        if(brk)
        {
            putchar('0');
        }else{
            putchar('1');
        }
    }
    puts("");
    return 0;
}