#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(x,y,z) for(int x=y;x<=z;x++)
#define per(x,y,z) for(int x=y;x>=z;x--)
const int N=1e6+7;
int T;
char s1[N],s2[N];
int c1[26],c2[26];
signed main()
{
	cin>>T;
	while(T--){
		cin>>s1+1>>s2+1;
		int n=strlen(s1+1),m=strlen(s2+1);
		rep(i,0,25) c1[i]=c2[i]=0;
		rep(i,1,n){
			c1[s1[i]-'a']++;
		}
		rep(i,1,m) c2[s2[i]-'a']++;
		bool flg=0;
		rep(i,0,25){
			if(c1[i]%2!=c2[i]%2){
				putchar('0');
				flg=1;
				break;
			}
		}
		if(flg==0) putchar('1');
	}
	return 0;
}