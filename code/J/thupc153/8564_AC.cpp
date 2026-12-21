/*
    Author: YZB
    Problem:
    Status:
*/
#include <bits/stdc++.h>
//#define int long long
#define FILE
using namespace std;
int n,a[300005],O,b[300005],c[300005];
void R(int x){a[x]^=1;}
vector<int> ans;
void calc(int oo){
	int ln=1;
	while(ln<n&&a[ln+1]==a[ln])ln++;
	if(oo){
		if(ln%3==0){
			for(int i=ln-1;i>=2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
		}
		else if(ln%3==2){
			for(int i=ln-1;i>2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ans.push_back(1),R(1),R(2);
		}
		else{
			ans.push_back(ln-1);
			R(ln-1),R(ln);
			ln-=2;
			for(int i=ln-1;i>2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ans.push_back(1),R(1),R(2);
		}
	}
	while(ln<n&&a[ln+1]==a[ln])ln++;
	while(ln<n){
		while(ln<n&&a[ln+1]==a[ln])ln++;
		if(ln==n)break;
		int l=ln+1,r=l;
		while(r<n&&a[l]==a[r+1])r++;
		if(r==n&&a[1]){
			if(ln%3==0){
				for(int i=ln-1;i>=2;i-=3){
					ans.push_back(i);
					R(i-1),R(i),R(i+1);
				}
			}
			else if(ln%3==2){
				for(int i=ln-1;i>2;i-=3){
					ans.push_back(i);
					R(i-1),R(i),R(i+1);
				}
				ans.push_back(1),R(1),R(2);
			}
			else{
				ans.push_back(ln-1);
				R(ln-1),R(ln);
				ln-=2;
				for(int i=ln-1;i>2;i-=3){
					ans.push_back(i);
					R(i-1),R(i),R(i+1);
				}
				ans.push_back(1),R(1),R(2);
			}
			return ;
		}
		if((r-l+1)%3==0){
			for(int i=l+1;i<r;i+=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ln=r;
		}
		else if((r-l+1)%3==2){
			while(r-l+1>=3)ans.push_back(l+1),R(l),R(l+1),R(l+2),l+=3,ln+=3;
			if(ln==2){
				ans.push_back(1);
				ans.push_back(3);
				ans.push_back(1);
			}
			else{
				ans.push_back(2);
				ans.push_back(1);
				ans.push_back(l);
			}
			R(l),R(r),ln=r;
		}
		else{
			while(r-l+1>=3)ans.push_back(l+1),R(l),R(l+1),R(l+2),l+=3;
			ans.push_back(l-2),ans.push_back(l-1);
			R(l),ln=r;
		}
	}
	if(a[1]){
		if(ln%3==0){
			for(int i=ln-1;i>=2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
		}
		else if(ln%3==2){
			for(int i=ln-1;i>2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ans.push_back(1),R(1),R(2);
		}
		else{
			ans.push_back(ln-1);
			R(ln-1),R(ln);
			ln-=2;
			for(int i=ln-1;i>2;i-=3){
				ans.push_back(i);
				R(i-1),R(i),R(i+1);
			}
			ans.push_back(1),R(1),R(2);
		}
	}
	return ;
}
bool fd(){
	for(int i=4;i<=n;i++)if(a[i]==a[i-1]&&a[i-1]==a[i-2]){
		int pt=i-2;
		int ri=i;
		while(ri<n&&a[ri+1]==a[ri])ri++;
		while(pt>1){
			if(pt==2||a[pt-1]==a[pt-2]){
				ans.push_back(ri-1);
				R(pt),R(ri),R(ri-1);
				ans.push_back(pt-1);
				R(pt-1),R(pt-2),R(pt);
			}
			else{
				ans.push_back(pt+1);
				R(pt),R(pt+1),R(ri);
				ans.push_back(pt);
				R(pt-1),R(pt),R(pt+1);
			}
			while(pt>1&&a[pt-1]==a[pt])pt--;
			while(a[ri]!=a[pt])ri--;
		}
		return 1;
	}
	return 0;
}
bool fd2(){
	for(int i=4;i<=n;i++)if(a[i]==a[i-1]&&a[i-1]==a[i-2]){
		ans.push_back(i-1),R(i-1),R(i-2),R(i);
		while(i>3&&a[i-1]==a[i-2]&&a[i-2]==a[i-3])i--;
		int pt=i-2;
		int ri=i;
		while(ri<n&&a[ri+1]==a[ri])ri++;
		while(pt>1){
			if(pt==2||a[pt-1]==a[pt-2]){
				ans.push_back(ri-1);
				R(pt),R(ri),R(ri-1);
				ans.push_back(pt-1);
				R(pt-1),R(pt-2),R(pt);
			}
			else{
				ans.push_back(pt+1);
				R(pt),R(pt+1),R(ri);
				ans.push_back(pt);
				R(pt-1),R(pt),R(pt+1);
			}
			while(pt>1&&a[pt-1]==a[pt])pt--;
			while(a[ri]!=a[pt])ri--;
		}
		return 1;
	}
	return 0;
}
bool fd3(){
	for(int i=n-2;i;i--)if(a[i]==a[i+1]&&a[i+1]==a[i+2]){
		O^=1;
		reverse(a+1,a+n+1);
		i=n-i+1;
		int pt=i-2;
		int ri=i;
		while(ri<n&&a[ri+1]==a[ri])ri++;
		while(pt>1){
			if(pt==2||a[pt-1]==a[pt-2]){
				ans.push_back(ri-1);
				R(pt),R(ri),R(ri-1);
				ans.push_back(pt-1);
				R(pt-1),R(pt-2),R(pt);
			}
			else{
				ans.push_back(pt+1);
				R(pt),R(pt+1),R(ri);
				ans.push_back(pt);
				R(pt-1),R(pt),R(pt+1);
			}
			while(pt>1&&a[pt-1]==a[pt])pt--;
			while(a[ri]!=a[pt])ri--;
		}
		return 1;
	}
	return 0;
}
bool fd4(){
	for(int i=n-2;i;i--)if(a[i]==a[i+1]&&a[i+1]==a[i+2]){
		O^=1;
		reverse(a+1,a+n+1);
		i=n-i+1;
		ans.push_back(i-1),R(i-1),R(i-2),R(i);
		while(i>3&&a[i-1]==a[i-2]&&a[i-2]==a[i-3])i--;
		int pt=i-2;
		int ri=i;
		while(ri<n&&a[ri+1]==a[ri])ri++;
		while(pt>1){
			if(pt==2||a[pt-1]==a[pt-2]){
				ans.push_back(ri-1);
				R(pt),R(ri),R(ri-1);
				ans.push_back(pt-1);
				R(pt-1),R(pt-2),R(pt);
			}
			else{
				ans.push_back(pt+1);
				R(pt),R(pt+1),R(ri);
				ans.push_back(pt);
				R(pt-1),R(pt),R(pt+1);
			}
			while(pt>1&&a[pt-1]==a[pt])pt--;
			while(a[ri]!=a[pt])ri--;
		}
		return 1;
	}
	return 0;
}
int solve(){
	O=0;
	ans.clear();
	cin>>n;
	for(int i=1;i<=n;i++){
		char c;
		cin>>c;
		a[i]=c-'0';
	}
	for(int i=1;i<=n;i++)c[i]=a[i];
	if(a[n-1]==a[n]){
		O=1;
		reverse(a+1,a+n+1);
	}
	if(a[1]==a[2]){
		int siz=(int)ans.size();
		for(int i=1;i<=n;i++)b[i]=a[i];
		calc(0);
		if((int)ans.size()>=n){
			while(ans.size()>siz)ans.pop_back();
			for(int i=1;i<=n;i++)a[i]=b[i];
			calc(1);
			if((int)ans.size()>=n){
				for(int i=1;i<=n;i++)a[i]=c[i];
				assert(a[1]==a[2]&&O);
				O=0,ans.clear();
				for(int i=1;i<=n;i++)b[i]=a[i];
				calc(0);
				if((int)ans.size()>=n){
					ans.clear();
					for(int i=1;i<=n;i++)a[i]=b[i];
					calc(1);
				}
			}
		}
	}
	else{
		for(int i=1;i<=n;i++)c[i]=a[i];
		bool Fl=fd();
		if(!Fl){
			cout<<"-1\n";
			return -1;
		}
		int sz=(int)ans.size();
		for(int i=1;i<=n;i++)b[i]=a[i];
		calc(0);
		if((int)ans.size()>=n){
			while(ans.size()>sz)ans.pop_back();
			for(int i=1;i<=n;i++)a[i]=b[i];
			calc(1);
//			cout<<"!"<<(int)ans.size()<<'\n';
			if((int)ans.size()>=n){
				ans.clear();
				for(int i=1;i<=n;i++)a[i]=c[i];
				bool Fl=fd2();
				sz=(int)ans.size();
				for(int i=1;i<=n;i++)b[i]=a[i];
				calc(0);
				if((int)ans.size()>=n){
					while(ans.size()>sz)ans.pop_back();
					for(int i=1;i<=n;i++)a[i]=b[i];
					calc(1);
					if((int)ans.size()>=n){
						ans.clear();
						for(int i=1;i<=n;i++)a[i]=c[i];
						bool Fl=fd3();
						sz=(int)ans.size();
						for(int i=1;i<=n;i++)b[i]=a[i];
						calc(0);
						if((int)ans.size()>=n){
							while(ans.size()>sz)ans.pop_back();
							for(int i=1;i<=n;i++)a[i]=b[i];
							calc(1);
							if((int)ans.size()>=n){
								ans.clear(),O=0;
								for(int i=1;i<=n;i++)a[i]=c[i];
								bool Fl=fd4();
								sz=(int)ans.size();
								for(int i=1;i<=n;i++)b[i]=a[i];
								calc(0);
								if((int)ans.size()>=n){
									while(ans.size()>sz)ans.pop_back();
									for(int i=1;i<=n;i++)a[i]=b[i];
									calc(1);
								}
							}
						}
					}
				}
			}
		}
	}
	if(O){
		for(int &x:ans)x=n-x+1;
	}
	reverse(ans.begin(),ans.end());
	cout<<(int)ans.size()<<'\n';
	for(int x:ans)cout<<x<<' ';
	cout<<'\n';
	return (int)ans.size();
}
bool Chk(int n,int S,vector<int> ar){
	int x=0;
	for(int i:ar){
		i--;
		int s=x,pr=-1,nx=n;
    	for(int j=i-1;~j;j--)if((x>>i&1)==(x>>j&1)){
    		pr=j;
    		break;
		}
		for(int j=i+1;j<n;j++)if((x>>i&1)==(x>>j&1)){
			nx=j;
			break;
		}
		s^=(1<<i);
		if(~pr)s^=(1<<pr);
		if(nx<n)s^=(1<<nx);
		x=s;
	}
	return (x==S);
}
signed main(){ 
#ifdef FILE
//    freopen(".in","r",stdin);
//    freopen("txt.out","w",stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
//    for(n=3;n<=20;n++){
//    	for(int s=0;s<(1<<n);s++){
//    		for(int i=1;i<=n;i++)a[i]=s>>(i-1)&1;
//    		int res=solve();
//    		if(res>=n){
//    			assert(0);
//			}
//			if(res!=-1){
//				if(!Chk(n,s,ans)){
//					cerr<<n<<'\n';
//					for(int i=1;i<=n;i++)cerr<<(s>>(i-1)&1);
//					cerr<<endl;
//				}
//			}
//		}
//	}
    int tc=0;
    cin>>tc;
    while(tc--)solve();
    return 0;
}
/*
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
asdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirthasdasdeogirth
*/
