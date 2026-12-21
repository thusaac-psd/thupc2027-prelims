#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
const int N = 1e5 + 5;
int n, tot;
bool flag = true;
char s[N];
void chkmax(int &a, int b){
    if (a < b){
        a = b;
    }
}
int main(){
    scanf("%d", &n);
    if (n & 1){
        printf("%d\n", (n + 1) / 2);
        fflush(stdout);
        for (int i = 1; i <= n / 2; i++){
            printf("%d %d\n", i, i + n / 2);
            fflush(stdout);
        }
        printf("%d %d\n", (n + 1) / 2, (n + 1) / 2);
        fflush(stdout);
    }
    else{
        printf("%d\n", n / 2);
        fflush(stdout);
        for (int i = 1; i <= n / 2; i++){
            printf("%d %d\n", i, i + n / 2 - 1);
            fflush(stdout);
        }
    }
    scanf("%s", s + 1);
    int m = strlen(s + 1);
    if (n & 1){
        if (s[m] == '1'){
            printf("%d\n", (n + 1) / 2);
        }
        else if (s[1] == '1'){
            int cnt = 0;
            for (int i = 1; i < m; i++){
                if (s[i] == '1'){
                    cnt++;
                }
                else{
                    break;
                }
            }
            printf("%d\n", cnt);
        }
        else if (s[m - 1] == '1'){
            int cnt = 0;
            for (int i = m - 1; i >= 1; i--){
                if (s[i] == '1'){
                    cnt++;
                }
                else{
                    break;
                }
            }
            printf("%d\n", n - cnt);
        }
        else{
            printf("%d\n", n);
        }
    }
    else{
        if (s[1] == '1'){
            int cnt = 0;
            for (int i = 1; i <= m; i++){
                if (s[i] == '1'){
                    cnt++;
                }
                else{
                    break;
                }
            }
            printf("%d\n", cnt);
        }
        else if (s[m] == '1'){
            int cnt = 0;
            for (int i = m; i >= 1; i--){
                if (s[i] == '1'){
                    cnt++;
                }
                else{
                    break;
                }
            }
            printf("%d\n", n - cnt);
        }
        else{
            printf("%d\n", n);
        }
    }
    fflush(stdout);
}