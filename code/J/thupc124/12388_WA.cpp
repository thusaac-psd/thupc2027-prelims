#include<bits/stdc++.h>
using namespace std;
#define N 800004
int n;
char c[N];
int rev;
vector<int> p;
void ins(int x){
    if(rev)p.push_back(n+1-x);
    else p.push_back(x);
}
int start;
void MoLing_qwq(){
    scanf("%d",&n);
    scanf("%s",c+1);
    rev=0;
    p.clear();
    if(c[n-1]=='0'&&c[n]=='0')rev^=1,reverse(c+1,c+n+1);
    if(c[1]=='0'&&c[2]=='0'){
        start=3;
        while(start<=n&&c[start]=='0')++start;
    }
    else{
        int pos=-1;
        for(int j=1;j<=n-2;++j)if(c[j]=='0'&&c[j+1]=='0'&&c[j+2]=='0'){
            pos=j;
            break;
        }
        if(pos==-1){
            for(int j=1;j<=n-2;++j)if(c[j]=='1'&&c[j+1]=='1'&&c[j+2]=='1'){
                pos=j;
                break;
            }
            if(pos==-1){puts("-1");return;}
            c[pos]=c[pos+1]=c[pos+2]='0',ins(pos+1);
            pos=-1;
            for(int j=1;j<=n-2;++j)if(c[j]=='0'&&c[j+1]=='0'&&c[j+2]=='0'){
                pos=j;
                break;
            }
        }
        int l=pos;
        while(l>=1&&c[l]=='0')--l;
        int r=pos;
        while(r<=n&&c[r]=='0')++r;
        // r-l>=4
        while(l>=1&&r<=n){
            if(l>=3&&c[l]=='1'&&c[l-1]=='1'&&c[l-2]=='1'){
                c[l]=c[l-1]=c[l-2]='0';ins(l-1);
                while(l>=1&&c[l]=='0')--l;
                continue;
            }
            if(r<=n-2&&c[r]=='1'&&c[r+1]=='1'&&c[r+2]=='1'){
                c[r]=c[r+1]=c[r+2]='0';ins(r+1);
                while(r<=n&&c[r]=='0')++r;
                continue;
            }
            if(l>=2&&c[l]=='1'&&c[l-1]=='1'){
                c[l+1]=c[r-2]=c[r-1]='1';ins(r-2);
                c[l-1]=c[l]=c[l+1]='0';ins(l);
                while(l>=1&&c[l]=='0')--l;
                r-=2;
                continue;
            }
            {
                c[l+1]=c[l+2]=c[r-1]='1';ins(l+2);
                c[l]=c[l+1]=c[l+2]='0';ins(l+1);
                while(l>=1&&c[l]=='0')--l;
                r-=1;
            }
        }
        if(r==n+1){
            rev^=1,reverse(c+1,c+n+1);
            swap(l,r);
            l=n+1-l,r=n+1-r;
        }
        int ps=1;
        while(ps<=n&&c[ps]=='0')++ps;
        start=ps;
    }
    {
        int r=start;
        int lst=n;
        while(lst>=1&&c[lst]=='0')--lst;
        while(r<=n){
            if(r<=n-2&&c[r]=='1'&&c[r+1]=='1'&&c[r+2]=='1'){
                c[r]=c[r+1]=c[r+2]='0';ins(r+1);
                while(r<=n&&c[r]=='0')++r;
                continue;
            }
            if(r==n||c[r+1]=='0'){
                c[r-1]=c[r-2]='1';ins(r-2);
                c[r-2]=c[r-1]=c[r]='0';ins(r-1);
                while(r<=n&&c[r]=='0')++r;
                continue;
            }
            // 0000110xxxx
            if(r==n-1){
                c[n-1]=c[n]='0';
                ins(n);
                break;
            }
            if(r==3||lst==r+1){
                c[r-1]=c[r-2]='1';ins(r-2);
                c[r-2]=c[r-1]=c[r]='0';ins(r-1);
                while(r<=n&&c[r]=='0')++r;
                continue;
            }
            int ps=r+2;
            while(c[ps]=='0')++ps;
            int L=ps;
            int R=L;
            while(R<n&&c[R+1]=='1')++R;
            if((R-L+1)%3==0){
                c[r-1]=c[r-2]='1';ins(r-2);
                c[r-2]=c[r-1]=c[r]='0';ins(r-1);
                while(r<=n&&c[r]=='0')++r;
                continue;
            }
            if((R-L+1)%3==1){
                c[r-1]=c[r-2]=c[r-3]='1';ins(r-2);
                c[r-1]=c[r]=c[r+1]='0';ins(r);
                c[r-1]=c[L-2]=c[L-1]='1';ins(L-2);
                c[r-3]=c[r-2]=c[r-1]='0';ins(r-2);
                while(r<=n&&c[r]=='0')++r;
                continue;
            }
            {
                c[r-1]=c[r-2]='1';ins(r-2);
                c[r-1]=c[r]=c[r+1]='0';ins(r);
                c[r-1]=c[r]=c[L-1]='1';ins(r);
                c[r]=c[r-2]=c[r-1]='0';ins(r-1);
                while(r<=n&&c[r]=='0')++r;
                continue;
            }
        }
    }
    reverse(p.begin(),p.end());
    cout<<p.size()<<endl;
    int siz=p.size();
    if(siz==0){
        cout<<endl;
        return;
    }
    for(int i=0;i<siz;++i){
        cout<<p[i];
        if(i==siz-1)cout<<endl;
        else cout<<" ";
    }
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--)MoLing_qwq();
    return 0;
}