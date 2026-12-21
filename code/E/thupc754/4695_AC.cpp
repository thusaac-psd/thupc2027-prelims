#include <bits/stdc++.h>
using namespace std;
int n;
string s;
int posl[100005],posr[100005];
int main(){
    cin>>n;
    int mid=(n+1)/2;
    cout<<mid<<endl;
    for(int i=1;i<=mid;i++){
        posl[i]=i;
        posr[i]=mid+i-1;
        cout<<i<<" "<<mid+i-1<<endl;
    }
    cout.flush();
    cin>>s;
    char pre=s[0];
    for(int i=1;i<s.size();i++){
        if(s[i]!=pre){
            if(s[i]=='1'){
                cout<<posr[i+1]<<endl;
                cout.flush();
                return 0;
            }
            else{
                cout<<posl[i]<<endl;
                cout.flush();
                return 0;
            }
        }
    }
    if(pre=='1'){
        cout<<mid<<endl;
        cout.flush();
    }
    else{
        cout<<n<<endl;
        cout.flush(); 
    }
    return 0;
}