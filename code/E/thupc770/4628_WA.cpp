#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;cin>>n;
    int m=(n+1)/2;
    cout<<m<<'\n';
    for(int i=0;i<m;i++){
        cout<<i+1<<' '<<m+1<<'\n';
    }
    cout<<m+1<<' '<<n<<'\n';
    cout.flush();
    string a;cin>>a;
    int p;
    if(a.find('1')==string::npos) {
        p=1;
    }else if(a[0]=='1'){
        int cnt=0;
        while(cnt<m&&a[cnt]=='1')++cnt;
        p=cnt+1;
    }else{
        int cnt=0;
        for (char c:a) {
            if (c=='1')++cnt;
        }
        p=2*m-cnt+1;
    }
    cout<<p;cout.flush();
    return 0;
}
