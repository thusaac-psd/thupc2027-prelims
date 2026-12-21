#include<iostream>
#include<string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin>>n;
    int m=0;
    while((1<<m)<n)m++;
    cout<<m<<"\n";
    cout.flush();
    for(int i=0;i<m;i++){
        int l=n+1,r=0;
        for(int p=1;p<=n;p++){
            if(p&(1<<i)){
                if(p<l)l=p;
                if(p>r)r=p;
            }
        }
        cout<<l<<" "<<r<<"\n";
        cout.flush();
    }
    string A;
    cin>>A;
    int p=0;
    for(int i=0;i<m;i++){
        if(A[i]=='1')p|=(1<<i);
    }
    cout<<p<<"\n";
    cout.flush();
    return 0;
}
