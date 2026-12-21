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
int T;
stg s1,s2;
int t1[28],t2[28];
int main() {
    T=read();
    while(T--) {
        cin>>s1;
        cin>>s2;
        if((s1.size()%2)!=(s2.size()%2)) {
            cout<<0;continue;
        }
        for(int i=0;i<=25;i++) t1[i]=t2[i]=0;
        for(int i=0;i<s1.size();i++) t1[s1[i]-'a']++;
        for(int i=0;i<s2.size();i++) t2[s2[i]-'a']++;
        int fl=0;
        for(int i=0;i<=25;i++) {
            if((t1[i]%2)!=(t2[i]%2)) {
                //cout<<i<<" "<<t1[i]<<" "<<t2[i]<<endl;
                cout<<0;fl=1;
                break;
            }
        }
        if(!fl) cout<<1;
    }
}