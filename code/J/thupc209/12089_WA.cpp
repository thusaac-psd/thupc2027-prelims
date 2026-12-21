#include <bits/stdc++.h>
#define For(i,a,b) for(int i=a;i<=b;i++)
#define Rev(i,a,b) for(int i=a;i>=b;i--)
using namespace std;

constexpr int N=6e5+5;

using ll = long long;

int n,a[N]; char s[N];

void FLIP(vector<int> lis)
{
    for(int x:lis) a[x]^=1;
}

void ANSWER(vector<int> ans)
{
    reverse(ans.begin(),ans.end());
    cout<<ans.size()<<'\n';
    for(int x:ans) cout<<x<<' ';; cout<<'\n';
}

vector<int> solve()
{
    vector<int> ans;
    int p=1;
    while(true) {
        while(p<=n&&a[p]==0) p++;
        if(p>n) break;
        int c=1;
        while(c<=2&&p+c<=n&&a[p+c]==1) c++;
        if(c==1) {
            FLIP({p-2,p-1}); ans.push_back(p-2);
            FLIP({p-2,p-1,p}); ans.push_back(p-1);
        }
        else if(c==2) {
            if(p==3){
                FLIP({1,2}); ans.push_back(1);
                FLIP({3,4}); ans.push_back(3);
                FLIP({1,2}); ans.push_back(1);
            }
            else if(p==n-1){
                FLIP({n-1,n}); ans.push_back(n);
                break;
            }
            // else if(p==n-3&&a[n]==1){
            //     cerr<<"hello\n";
            //     FLIP({p-2,p-1}); ans.push_back(p-2);
            //     FLIP({p-2,p,p+1}); ans.push_back(p);
            //     FLIP({p,p+1,p+2}); ans.push_back(p+1);
            //     FLIP({p-1,p,p+1}); ans.push_back(p);
            //     FLIP({n-1,n}); ans.push_back(n);
            //     break;
            // }
            else{
                FLIP({1,2,p-1}); ans.push_back(2);
                FLIP({1,2}); ans.push_back(1);
                FLIP({p-1,p,p+1}); ans.push_back(p);
            }
        }
        else if(c==3) {
            FLIP({p,p+1,p+2}); ans.push_back(p+1);
        }
        else assert(0);
    }
    For(i,1,n) assert(a[i]==0);
    return ans;
}

vector<int> Mian()
{
    vector<int> ans;

    if(a[1]==a[2]&&a[2]==a[3]) {
        if(a[1]==1) FLIP({1,2,3}), ans.push_back(2);
        auto tmp = solve();
        for(int x:tmp) ans.push_back(x);
    }
    if(a[n-2]==a[n-1]&&a[n-1]==a[n]) {
        if(a[n]==1) FLIP({n-2,n-1,n}), ans.push_back(n-1);
        reverse(a+1,a+n+1);
        auto tmp = solve();
        for(int x:tmp) ans.push_back(n-x+1);
    }
    
    if(a[1]==a[2]) {
        if(a[1]==1) FLIP({1,2}), ans.push_back(1);
        auto tmp = solve();
        for(int x:tmp) ans.push_back(x);
        return ans;
    }
    if(a[n-1]==a[n]) {
        if(a[n]==1) FLIP({n-1,n}), ans.push_back(n);
        reverse(a+1,a+n+1);
        auto tmp = solve();
        for(int x:tmp) ans.push_back(n-x+1);
        return ans;
    }

    For(i,2,n-1) if(a[i-1]==a[i]&&a[i]==a[i+1]) {
        if(a[i]==1) FLIP({i-1,i,i+1}), ans.push_back(i);
        int l=i-2, r=i+2;
        while(l>=1&&a[l]==0) l--;
        while(r<=n&&a[r]==0) r++;
        while(true) {
            while(l>=1&&a[l]==0) l--;
            if(l<1) break;
            while(true){
                while(r<=n&&a[r]==0) r++;
                if(r<=n-2&&a[r]==1&&a[r+1]==1&&a[r+2]==1){
                    FLIP({r,r+1,r+2}); ans.push_back(r+1);
                    r+=3;
                }
                else break;
            }
            int c=1;
            while(c<=2&&l-c>=1&&a[l-c]==1) c++;
            if(c==3){
                FLIP({l-2,l-1,l}); ans.push_back(l-1);
                l-=3; c-=3;
            }
            else if(c==1) {
                FLIP({l+1,l+2,r-1}); ans.push_back(l+2);
                FLIP({l,l+1,l+2}); ans.push_back(l+1);
                r--;
            }
            else if(c==2) {
                FLIP({l+1,r-2,r-1}); ans.push_back(r-2);
                FLIP({l-1,l,l+1}); ans.push_back(l);
                r-=2;
            }
            else assert(0);
        }
        auto tmp = solve();
        for(int x:tmp) ans.push_back(x);
        return ans;
    }
    
    return vector<int>{-1};
}

int main()
{
    ios::sync_with_stdio(0); cin.tie(0);

    int T=1;
    cin>>T;
    while(T--){
        cin>>n>>(s+1);
        For(i,1,n) a[i]=s[i]-'0';
        auto ans1 = Mian();
        if(ans1.size()&&ans1[0]==-1) { cout<<"-1\n"; continue; }
        For(i,1,n) a[n-i+1]=s[i]-'0';
        auto ans2 = Mian();
        for(int& x:ans2) x=n-x+1;
        if(ans1.size()<ans2.size()) ANSWER(ans1);
        else ANSWER(ans2);
    }
    return 0;
}