#include<bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0)
    int n;
    cin>>n;
    int m=0;
    while((1<<m)<n) m++;
    cout<<m<<'\n';
    cout.flush();
    pair<int,int>q[20];
    int l=1,r=n;
    for(int i=0;i<m;i++){
        int mid=(l+r)/2;
        q[i]={l,mid};
        cout<<l<<" "<<mid<<'\n';
        cout.flush();
    }
    string a;
    cin>>a;
    int pl=1,pr=n;
    for(char c:a){
        int mid=(pl+pr)/2;
        if(c=='1') pr=mid;
        else pl=mid+1;
    }
    cout << pl << '\n';
    cout.flush();
    return 0;
}
