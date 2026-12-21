#include<bits/stdc++.h>
#define endl "\n"
using namespace std;
int n,ans=1;
string s;
int main(){
    cin>>n;
    if(n==2){
        cout<<1<<endl;
        cout.flush();
        cout<<"1 1"<<endl;
        cout.flush();
        cin>>s;
        if(s[0]=='1'){
			cout<<1<<endl;
			cout.flush();
		}
        else{
			cout<<2<<endl;	
			cout.flush();
		}
        return 0;
    }
    cout<<(n+1)/2<<endl;
    cout.flush();
    cout<<1<<" "<<(n+1)/2<<endl;
    cout.flush();
    for(int i=2;i<=(n+1)/2;i++){
		cout<<i<<" "<<n-i+1<<endl;
		cout.flush();
	}
    cin>>s;
    s+='0';
    for(int i=1;i<=(n+1)/2-1;i++)if(s[i]=='1'&&s[i+1]=='0')ans=i+1;
    if(s[0]=='1')cout<<ans<<endl;
    else cout<<n-ans+1<<endl;
    cout.flush();
    return 0;
}