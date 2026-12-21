#include<bits/stdc++.h>
#define pow power
#define ll long long
#define ull unsigned long long
using namespace std;
template<typename T>void read(T &x)
{
    x=0;int f=1;
    char c=getchar();
    for(;!isdigit(c);c=getchar()) if(c=='-') f=-1;
    for(;isdigit(c);c=getchar()) x=(x<<3)+(x<<1)+c-'0';
    x=x*f;
}
template<typename T>inline void write(T x)
{
    if(x==0)
    {
        putchar('0');
        return;
    }
    int len=0;
    short c[55];
    if(x<0) x=-x,putchar('-');
    while(x) c[len++]=x%10+'0',x/=10;
    while(len--) putchar(c[len]);
}
template<typename T>void writeln(T x)
{
    write(x);
    putchar('\n');
}
template<typename T>void writesp(T x)
{
    write(x);
    putchar(' ');
}
string s;
int main(){
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++){
        cout<<i<<" "<<i+m-1<<endl;
    }
    cin>>s;
    if(s[0]=='1'){
        int fl=0;
        while(fl<m&&s[fl]=='1') fl++; 
        cout<<fl<<endl;
    }
    else{
        int fl=m-1;
        while(fl>=0&&s[fl]=='1') fl--;
        cout<<n-(m-1)+fl<<endl;
    }
    return 0;
}