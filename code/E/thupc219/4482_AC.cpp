#include <iostream>
#include <string>
using namespace std;

const int maxn=100005;
int n,m,l,r,ans[maxn],p=-1;
string s;
bool all_in(){
    for (int i=0;i<m;i++){
        if (ans[i]==0){return 0;}
    }
    return 1;
}

bool all_out(){
    for (int i=0;i<m;i++){
        if (ans[i]==1){return 0;}
    }
    return 1;
}
int main(){
    cin>>n;
    m=(n+1)/2;
    cout<<m<<endl;cout.flush();
    for (int i=0;i<m;i++){
        cout<<i+1<<" "<<i+m<<endl;cout.flush();
    }
    cin>>s;
    for (int i=0;i<m;i++){
        ans[i]=(s[i]=='1');
    }
    for (int i=0;i<m-1;i++){
        if (ans[i]==0&&ans[i+1]==1){
            p=i+m;
        }
        else if (ans[i]==1&&ans[i+1]==0){
            p=i;
        }
    }
    if (all_in()){
        p=m-1;
    }
    else if (all_out()){
        p=n-1;
    }
    cout<<p+1<<endl;cout.flush();
}