#include<bits/stdc++.h>
using namespace std;
int n;
char s[300005];
int a[300005],b[300005];
void solve(){
    scanf("%d",&n);
    scanf("%s",s+1);
    for(int i=1;i<=n;i++)a[i]=s[i]^'0',b[i]=0;
    int pos=0;
    for(int i=1;i<=n;i++)if((i==1||s[i]==s[i-1])&&(i==n||s[i]==s[i+1]))pos=i;
    if(!pos)return puts("-1"),void();
    vector<int> ans;
    if(s[pos]=='1'){
        if(pos==n&&s[n-2]=='1')pos--;
        ans.push_back(pos);
        if(pos>1)s[pos-1]='0';
        s[pos]='0';
        if(pos<n)s[pos+1]='0';
    }
    int l=max(1,pos-1),r=min(n,pos+1);
    while(l>1&&s[l-1]=='0')l--;
    while(r<n&&s[r+1]=='0')r++;
    while(l>1&&r<n){
        if(l-3>=1&&s[l-2]=='1'&&s[l-3]=='1'){
            ans.push_back(l-2);
            s[l-1]=s[l-2]=s[l-3]='0';
        }else if(r+3<=n&&s[r+2]=='1'&&s[r+3]=='1'){
            ans.push_back(r+2);
            s[r+1]=s[r+2]=s[r+3]='0';
        }else if(l-2>=1&&s[l-2]=='1'){
            ans.push_back(r-1);
            s[l]=s[r-1]=s[r]='1';
            ans.push_back(l-1);
            s[l-2]=s[l-1]=s[l]='0';
            ans.push_back(r);
            s[r-1]=s[r]=s[r+1]='0';
        }else if(r+2<=n&&s[r+2]=='1'){
            ans.push_back(l+1);
            s[l]=s[l+1]=s[r]='1';
            ans.push_back(r+1);
            s[r]=s[r+1]=s[r+2]='0';
            ans.push_back(l);
            s[l-1]=s[l]=s[l+1]='0';
        }else{
            if(l==2){
                ans.push_back(r-1);
                s[l]=s[r-1]=s[r]='1';
                ans.push_back(1);
                s[1]=s[2]='0';
                ans.push_back(r);
                s[r-1]=s[r]=s[r+1]='0';
            }else if(r==n-1){
                ans.push_back(l+1);
                s[l]=s[l+1]=s[r]='1';
                ans.push_back(n);
                s[n-1]=s[n]='0';
                ans.push_back(l);
                s[l-1]=s[l]=s[l+1]='0';
            }else{
                ans.push_back(l+1);
                s[l]=s[l+1]=s[r]='1';
                ans.push_back(l);
                s[l-1]=s[l]=s[l+1]='0';
                r--;
            }
        }
        while(l>1&&s[l-1]=='0')l--;
        while(r<n&&s[r+1]=='0')r++;
    }
    while(l>1){
        if(l-3>=1&&s[l-3]=='1'&&s[l-2]=='1'){
            ans.push_back(l-2);
            s[l-3]=s[l-2]=s[l-1]='0';
        }else if(l-2>=1&&s[l-2]=='1'){
            if(l==n-1){
                ans.push_back(n);
                s[n-1]=s[n]='1';
                ans.push_back(n-2);
                s[n-3]=s[n-2]='0';
                ans.push_back(n);
                s[n-1]=s[n]='0';
            }else{
                ans.push_back(n-1);
                s[l]=s[n-1]=s[n]='1';
                ans.push_back(l-1);
                s[l-2]=s[l-1]=s[l]='0';
                ans.push_back(n);
                s[n-1]=s[n]='0';
            }
        }else{
            ans.push_back(l+1);
            s[l]=s[l+1]='1';
            ans.push_back(l);
            s[l-1]=s[l]=s[l+1]='0';
        }
        while(l>1&&s[l-1]=='0')l--;
    }
    while(r<n){
        if(r+3<=n&&s[r+2]=='1'&&s[r+3]=='1'){
            ans.push_back(r+2);
            s[r+1]=s[r+2]=s[r+3]='0';
        }else if(r+2<=n&&s[r+2]=='1'){
            if(r==2){
                ans.push_back(1);
                s[1]=s[2]='1';
                ans.push_back(3);
                s[3]=s[4]='0';
                ans.push_back(1);
                s[1]=s[2]='0';
            }else{
                ans.push_back(2);
                s[1]=s[2]=s[r]='1';
                ans.push_back(r+1);
                s[r]=s[r+1]=s[r+2]='0';
                ans.push_back(1);
                s[1]=s[2]='0';
            }
        }else{
            ans.push_back(r-1);
            s[r-1]=s[r]='1';
            ans.push_back(r);
            s[r-1]=s[r]=s[r+1]='0';
        }
        while(r<n&&s[r+1]=='0')r++;
    }
    // assert(ans.size()<n);
    reverse(ans.begin(),ans.end());
    printf("%d\n",(int)ans.size());
    for(int i:ans)printf("%d ",i);puts("");
    // for(int i:ans){
    //     int l=i-1,r=i+1;
    //     while(l>=1&&b[l]!=b[i])l--;
    //     while(r<=n&&b[r]!=b[i])r++;
    //     if(l>=1)b[l]^=1;
    //     if(r<=n)b[r]^=1;
    //     b[i]^=1;
    // }
    // for(int i=1;i<=n;i++)assert(a[i]==b[i]);
}
int main(){
    // freopen("1.in","r",stdin);
    // freopen("1.out","w",stdout);
    int _;scanf("%d",&_);
    while(_--)solve();
    return 0;
}