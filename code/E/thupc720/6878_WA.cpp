#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin>>n;
    cout<<(n+1)/2<<endl;
    fflush(stdout);
    for(int i=1;i<=n/2;i++){
        cout<<i+1<<' '<<i+n/2<<endl;
        fflush(stdout);
    }
    if(n%2==1) cout<<n<<' '<<n<<endl;
    fflush(stdout);
    string s;
    cin>>s;
    int f=0;
    int ge=0;
    if(n%2==1&&s[(n-1)/2]=='1'){
    	cout<<n;
    	fflush(stdout);
    	return 0;
	}
    for(int i=0;i<s.size();i++){
    	if(i==0){
    		f=(s[i]-'0');
		}
		if(f==1){
			if(s[i]=='1') ge++;
			else break;
		}
		if(f==0){
			if(s[i]=='0') ge++;
			else break;
		}
	}
	if(f==0&&ge==n/2) cout<<1;
	else if(f==0) cout<<n/2+ge+1;
	else cout<<ge+1;
	fflush(stdout);
    return 0;
}
