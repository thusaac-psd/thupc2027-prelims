#include<bits/stdc++.h>
#define ll long long
using namespace std;

int n;
string s;
vector<int> ans;
namespace yixing{
    inline void filp(int p){s[p]=(s[p]=='0'?'1':'0');}
    inline void three(int i,int j,int k){
        filp(i),filp(j),filp(k);
        ans.push_back(j);
    }
    inline void two(int x,int y){//x geng jia kao jin duan dian
        filp(x),filp(y);
        ans.push_back(x);
    }
    inline void move1(int x,int y,int d,int k){//d fangxiang k ge shu
        if (k==1){
            three(x+d,x+2*d,y-d);
            three(x,x+d,x+2*d);
        }else {
            three(x+d,y-2*d,y-d);
            three(x-d,x,x+d);
        }
    }
    inline void finish(int x,int y,int d){
        while (1<=x&&x<=n){
            if (s[x]=='0'){x-=d;continue;}
            if (s[x-2*d]=='1'&&s[x-d]=='1'){
                three(x-2*d,x-d,x);
            }else if (s[x-d]!='1'){
                two(x+2*d,x+d);
                three(x+2*d,x+d,x);
            }else {
                if (abs(y-x)==3){
                    two(x+2*d,x+d);
                    two(x,x-d);
                }else move1(x,y,d,2);
                two(y-d,y-2*d);
            }
            x-=d;
        }
    }
    inline bool solved(){
        int l=0,r=0;
        for (int i=2;i<n;i++){
            if (s[i-1]==s[i]&&s[i]==s[i+1]){
                if (s[i]=='1')three(i-1,i,i+1);
                l=i-2,r=i+2;
                break;
            }
        }
        if (!r){
            if (s[1]==s[2]){
                if (s[1]=='1')two(1,2);
                l=0,r=3;
            }else if (s[n]==s[n-1]){
                if (s[n]=='1')two(n,n-1);
                l=n-2,r=n+1;
            }else return 0;
        }
        while (1){
            while (l>=1&&s[l]=='0')l--;
            while (r<=n&&s[r]=='0')r++;
            if (!l||r>n)break;
            //(l,r) -> 0 sl=1 sr=1
            // int nl=l,nr=r;
            // while (nl>=1&&s[nl-1]=='1')nl--;
            // while (nr<=n&&s[nr+1]=='1')nr++;
            // int a=l-nl+1,b=nr-r+1;
            if (s[r+1]=='1'){
                if (s[r+2]=='1')three(r,r+1,r+2);
                else {
                    move1(l,r,1,1);
                    three(r-1,r,r+1);
                }
            }else if (s[l-1]=='1'){
                if (s[l-2]=='1')three(l-2,l-1,l);
                else {
                    move1(l,r,1,2);
                    three(r-2,r-1,r);
                }
            }else if (l==1){
                move1(r,l,-1,1);
                two(1,2);
            }else {
                move1(l,r,1,1);
                r--;
                if (r==n-1)two(n,n-1);
            }
        }
        if (l)finish(l,n+1,1);
        else if (r<=n)finish(r,0,-1);
        return 1;
    }
    inline void Main(){
        cin>>n>>s;
        s="#"+s+'#';
        ans.clear();
        if (!solved())return cout<<-1<<"\n",void();
        reverse(ans.begin(),ans.end());
        cout<<ans.size()<<"\n";
        for (int i:ans)cout<<i<<" ";
        cout<<"\n";
    }
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;cin>>T;
    while (T--)yixing::Main();
    return 0;
}