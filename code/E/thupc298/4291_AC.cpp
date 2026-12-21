#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ri register int
#define ld long double
#define stg string
#define Cn const
using namespace std;
int read() {
    int r=0,flag=1;char c = getchar();
    while(c<'0'||c>'9') {if(c=='-') flag=-1;c=getchar();}
    while(c<='9'&&c>='0') {r=(r<<1)+(r<<3)+(c-'0');c=getchar();}
    return r*flag;
}
stg str;
int m,n;
int main() {
    n=read();
    m=(n+1)/2;
    cout<<m<<endl;
    for(int i=1;i<=m;i++) {
        cout<<i<<" "<<min(i+m-1,n)<<endl;
    }
    cin>>str;
    int k=0;
    for(int i=0;i<m;i++) k+=(str[i]-'0');
    if(str[0]=='0') cout<<2*m-k;
    else cout<<k;cout<<endl;
}