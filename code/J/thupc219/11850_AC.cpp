#include <iostream>
#include <string>
using namespace std;

const int maxn=300005;
int T,n,a[maxn],ans[maxn],cnt,L,R;
string s;
bool check(){
    for (int i=1;i<=n-2;i++){
        if (a[i]==a[i+1]&&a[i+1]==a[i+2])
        {
            L=i;R=i+2;
            if (a[i]){
                ans[++cnt]=i+1;
                a[i]^=1;a[i+1]^=1;a[i+2]^=1;
            }
            return 1;
        }
    }
    if (a[1]==a[2]){
        L=1;R=2;
        if (a[1]){
            ans[++cnt]=1;a[1]^=1;a[2]^=1;
        }
        return 1;
    }
    if (a[n-1]==a[n])
    {
        L=n-1;R=n;
        if (a[n]){ans[++cnt]=n;a[n]^=1;a[n-1]^=1;}
        return 1;
    }
    return 0;
}

void expand(){
    while (L>1&&a[L-1]==0){
        --L;
    }
    while (R<n&&a[R+1]==0){
        ++R;
    }
}

void solve(int x,int y,int z){
    ans[++cnt]=y;
    a[x]^=1;a[y]^=1;a[z]^=1;
}
void solve1(){
    if (R+2<=n&&a[R+2]){
        solve(L,L+1,R);
        solve(L-1,L,L+1);
        solve(R,R+1,R+2);
    }
    else if (L>=3&&a[L-2]){
        solve(L,R-1,R);
        solve(L-2,L-1,L);
        solve(R-1,R,R+1);
    }
    else if (L==2){
        solve(L,R-1,R);
        solve(R-1,R,R+1);
        ans[++cnt]=1;
        a[1]^=1;a[2]^=1;
    }
    else{
        solve(L,L+1,R);
        solve(L-1,L,L+1);
        if (R==n-1){
            ans[++cnt]=n;
            a[n]^=1;a[n-1]^=1;
        }
        else{
            R--;
        }
    }
}

void solve2(int d){
    int p=(d==1?R+1:L-1),ed=(d==1?n:1),l=d*(ed-p)+1;
    if (l>=3&&a[p+d]&&a[p+2*d]){
        solve(p,p+d,p+2*d);return;
    }
    bool flag=(l>=2&&a[p+d]);
    int edge=(d==1?1:n);
    if (!flag){
        ans[++cnt]=p-2*d;
        a[p-2*d]^=1;a[p-d]^=1;
        solve(p-2*d,p-d,p);
    }else if (l==2){
        ans[++cnt]=ed;
        a[ed]^=1;a[p]^=1;
    }
    else if (R-L+1==2){
        ans[++cnt]=edge;ans[++cnt]=p;ans[++cnt]=edge;
        a[p]^=1;a[p+d]^=1;
    }
    else{
        solve(edge,edge+d,p-d);
        solve(p-d,p,p+d);
        ans[++cnt]=edge;
        a[edge]^=1;a[edge+d]^=1;
    }
}
int main(){
    cin>>T;
    while (T--){
        cin>>n>>s;cnt=0;
        for (int i=1;i<=n;i++){
            a[i]=(s[i-1]=='1');
        }
        if (!check()){
            cout<<-1<<endl;continue;
        }
        expand();
        while (L>1||R<n){
            if (L>1&&R<n){
                solve1();
            }
            else{
                solve2(L==1?1:-1);
            }
            expand();
        }
        cout<<cnt<<endl;
        for (int i=cnt;i>=1;i--){
            cout<<ans[i]<<" ";
        }
        cout<<endl;
    }
}