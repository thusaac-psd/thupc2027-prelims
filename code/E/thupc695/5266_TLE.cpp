#include <bits/stdc++.h>
using namespace std;
vector<pair<int,int>>v;
signed main()
{
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
    int m;
    cin>>m;
    cout<<(m+1)/2<<'\n';
    for(int i=1;i<=(m+1)/2;i++){
        cout<<i+1<<' '<<min(i+(m+1)/2,m)<<'\n';
    }
    fflush(stdout);
    string s;
    cin>>s;
    int cnt=0,l=-1,r=-1;
    for(char c:s){
        if(c=='1'){
            if(l==-1){
                l=cnt+1;
            }
            r=cnt+1;
        }
        cnt++;
    }
    if(l==-1){
        cout<<1<<'\n';
    }else if(l==1){
        cout<<r+1<<'\n';
    }else{
        cout<<l+m<<'\n';
    }
    fflush(stdout);
	return 0;
}