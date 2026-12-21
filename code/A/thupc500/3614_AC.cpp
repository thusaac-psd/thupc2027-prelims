#include <iostream>
using namespace std;
#define N 1000006
int T;
int t[26];
char a[N],b[N];
int main() {
    // Your code here
    scanf("%d",&T);
    while(T--){
        scanf("%s%s",a,b);
        for(int c=0;c<26;c++) t[c]=0;
        for(int c=0;a[c]!='\0';c++) t[a[c]-'a']++;
        for(int c=0;b[c]!='\0';c++) t[b[c]-'a']--;
        for(int c=0;c<26;c++) if(t[c]%2!=0){
            putchar('0');
            goto next;
        }
        putchar('1');
        next:;
    }
    return 0;
}
