#include <bits/stdc++.h>
// #define BIG
#define MID
#ifdef BIG
#define int __int128
#endif
#ifdef MID
#define int long long
#endif
using namespace std;
int T,c1[26],c2[26];
string A,B;
// inline int read(){
//     int ret=0,f=1;
//     char c=getchar();
//     while(!isdigit(c)){if(c=='-')f=-f;c=getchar();}
//     while(isdigit(c)){ret=ret*10+c-'0';c=getchar();}
//     return ret*f;
// }
// inline void write(int x){
//     if(x<0)putchar('-'),x=-x;
//     if(x>9)write(x/10);
//     putchar(x%10+'0');
// }
// inline void writesp(int x){write(x),putchar(' ');}
// inline void writeln(int x){write(x),putchar('\n');}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>T;
    while(T--){
        cin>>A>>B;
        memset(c1,0,sizeof c1);
        memset(c2,0,sizeof c2);
        for(auto c:A)c1[c-'a']++;
        for(auto c:B)c2[c-'a']++;bool ok=1;
        for(int i=0;i<26;i++)
            if(c1[i]%2!=c2[i]%2)ok=0;
        cout<<ok;
    }
    return 0;
}