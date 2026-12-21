#include <iostream>
#include <cstring>
using namespace std;
const int N=1e6+5;
int T;
int t[200];
void solve(){
    memset(t,0,sizeof t);
    char c;
    for(c=getchar();!(c>='a'&&c<='z');c=getchar()) ;
    t[c]++;
    for(c=getchar();c>='a'&&c<='z';c=getchar()) t[c]++;
    for(c=getchar();!(c>='a'&&c<='z');c=getchar()) ;
    t[c]++;
    for(c=getchar();c>='a'&&c<='z';c=getchar()) t[c]++;
    for(int i='a';i<='z';i++){
        if(t[i]&1){
            putchar('0');
            return ;
        }
    }
    putchar('1');
}
int main(){
    cin>>T;
    while(T--) solve();
    return 0;
}
