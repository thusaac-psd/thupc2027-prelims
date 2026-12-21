//
// Created by weirh on 2026/12/13.
//
#include<bits/stdc++.h>
using namespace std;
int num1[30],num2[30];
int readint() {
    int k = 0, f = 1, c = getchar();
    for (; !isdigit(c); c = getchar()) if (c == '-') f = -1;
    for (; isdigit(c); c = getchar()) k = k * 10 + (c ^ 48);
    return k * f;
}
//出处：https://www.luogu.com.cn/article/ezv2h8q1
uint8_t fr[17];
inline char* to_str(int x) {
    if (x == 0) return "0";
    if (x == -2147483648) return "-2147483648";
    uint8_t *tot = fr + 17;
    if (x < 0) putchar(45), x = -x;
    while(x) *(-- tot) = x % 10 | 48, x /= 10;
    return (char*)tot;
}
//出处：https://www.luogu.me/paste/sox0hs4o
int main() {
    int n;
    n=readint();
    int m=n+1;
    m=m/2;
    if (n==2) {
        cout<<1<<'\n';
        cout<<2<<' '<<2<<'\n';
        fflush(stdout);
        string s;
        cin>>s;
        if (s=="1") cout<<2<<'\n';
        else cout<<1<<'\n';
        return 0;
    }
    fputs(to_str(m),stdout);
    putchar('\n');
    for (int i=1;i<=m;i++) {
        if (i==1){
            putchar('2');
            putchar(' ');
            putchar('3');
            putchar('\n');
        }
        else if (i==m){
            fputs(to_str(2*i-1),stdout);
            putchar(' ');
            fputs(to_str(n),stdout);
            putchar('\n');
        }
        else {
            fputs(to_str(2*i-1),stdout);
            putchar(' ');
            fputs(to_str(2*i+1),stdout);
            putchar('\n');
        }
    }
    fflush(stdout);
    string s;
    s.resize(100005);
    scanf("%s",&s[0]);
    int idx=-114514;
    for (int i=0;i<m;i++) {
        if (s[i]==1) {
            idx=i;
            break;
        }
    }
    if (idx==-114514){
        fputs(to_str(1),stdout);
        putchar('\n');
    }
    else if (s[idx+1]==1) {
        fputs(to_str(2*idx+3),stdout);
        putchar('\n');
    }else if (idx==m-1) {
        fputs(to_str(n),stdout);
        putchar('\n');
    }
    else{
        fputs(to_str(2*idx+2),stdout);
        putchar('\n');
    }
    fflush(stdout);
}
//2 3 1+2 0
//3 5 +2 1
//5 7 +2
//7 9
//(8+1)/2
//(9+1)/2