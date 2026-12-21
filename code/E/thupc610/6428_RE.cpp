#include<bits/stdc++.h>
using namespace std;
const int N=110;
int n;
int cnt=0,l[N],r[N];
string s;
int main(){
    cin>>n;
    l[1]=1,r[1]=2;
    if(n == 2){
        cout<<1<<endl;fflush(stdout);
        cout<<"1 1"<<endl;fflush(stdout);
        string s;cin>>s;
        cout<<((s[0]=='1')?1:2)<<endl;
        fflush(stdout);
        return 0;
    }
    int cnt=2;
    for(cnt=2;;cnt++){
        l[cnt]=(cnt-1)*2,r[cnt]=cnt*2;
        if(r[cnt]>=n){
            if(r[cnt]==n) r[cnt]=n-1;
            else r[cnt]=n;
            break;
        }
    }
    cout<<cnt<<endl;
    fflush(stdout);
    for(int i=1;i<=cnt;i++){
        cout<<l[i]<<' '<<r[i]<<endl;
        fflush(stdout);
    }
    cin>>s;
    s="*"+s+"0";
    int pos=-1;
    for(int i=1;i<=cnt;i++){
        if(s[i]=='1'){
            pos=i;
            break;
        }
    }
    if(pos==-1) cout<<n<<endl;
    else if(s[pos+1]=='1') cout<<r[pos]<<endl;
    else{
        if(pos==1) cout<<1<<endl;
        else if(pos==cnt) cout<<r[cnt]<<endl;
        else cout<<l[pos]+1<<endl;
    }
    fflush(stdout);
    return 0;
}