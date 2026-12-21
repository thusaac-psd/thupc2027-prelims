#include <bits/stdc++.h>
#define int long long
using namespace std;
int T, c1[26], c2[26];
string s, t;

// template<typename type>
// inline void read(type &x){
//     x=0;bool flag(0);char ch=getchar();
//     while(!isdigit(ch)) flag=ch=='-',ch=getchar();
//     while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
//     flag?x=-x:0;
// }
// template<typename type>
// inline void write(type x){
//     x<0?x=-x,putchar('-'):0;static short Stack[50],top(0);
//     do Stack[++top]=x%10,x/=10; while(x);
//     while(top) putchar(Stack[top--]|48);
//     putchar('\n');
// }


signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> T;
    while(T--){
        cin >> s >> t;
        memset(c1, 0, sizeof(c1));
        memset(c2, 0, sizeof(c2));
        for( int i = 0; i < s.size(); i++ ) c1[s[i] - 'a']++;
        for( int i = 0; i < t.size(); i++ ) c2[t[i] - 'a']++;
        bool flag = 1;
        for( int i = 0; i < 26; i++ ){
            if((c1[i] & 1) != (c2[i] & 1)){
                flag = 0;
                break;
            }
        }
        if(flag) putchar('1');
        else putchar('0');
    }
    return 0;
}
// xx
// yxyx
// 
// yy

// 两个字符可以 swap
// 