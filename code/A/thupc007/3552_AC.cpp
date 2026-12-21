#include <iostream>
#include <cstring>
#include <cstdio>

using namespace std;

int t;
char a[10000007];
char b[10000007];

int main() {
    scanf("%d", &t);
    while(t--) {
        scanf("%s%s", a, b);
        int lena = strlen(a);
        int lenb = strlen(b);
        int cnt[26] = {};
        for(int i = 0;i < lena;i++) {
            cnt[a[i] - 'a'] ^= 1;
        }
        for(int i = 0;i < lenb;i++) {
            cnt[b[i] - 'a'] ^= 1;
        }
        int f = 0;
        for(int i = 0;i < 26;i++) f |= cnt[i];
        printf("%d", f ^ 1);
    }
    return 0;
}
