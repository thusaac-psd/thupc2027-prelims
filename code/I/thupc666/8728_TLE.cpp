#include<bits/stdc++.h>
using namespace std;
long long T,a,b,c,d,e,f,aa,bb,cc,dd,ee,ff,ans;
__int128 x,y,xx,yy,o=1;
void dfs(long long a,long long b,long long c,long long d,long long e,long long f,long long g){
	if(ans)return;
	if((a-c)==(aa-cc)&&(a-e)==(aa-ee)&&(b-d)==(bb-dd)&&(b-f)==(bb-ff)){
		x=(b-d)*o*(a-e)-(a-c)*o*(b-f),y=(b-bb)*o*(a-e)-(a-aa)*o*(b-f);
		if(y%x==0){
			xx=y/x;
			if(a-e!=0){
				x=a-e,y=(a-aa)-(a-c)*o*xx;
				if(y%x==0){
					yy=y/x;
					if((xx-yy)%3==0)ans=1;
				}
			}
			else{
				x=b-f,y=(b-bb)-(b-d)*o*xx;
				if(y%x==0){
					yy=y/x;
					if((xx-yy)%3==0)ans=1;
				}
			}
		}
	}
	if(g<=6){
		dfs(c+e-a,d+f-b,c,d,e,f,g+1),dfs(a,b,a+e-c,b+f-d,e,f,g+1),dfs(a,b,c,d,a+c-e,b+d-f,g+1);
	}
}
int main(){
	cin>>T;
	while(T--){
		cin>>a>>b>>c>>d>>e>>f>>aa>>bb>>cc>>dd>>ee>>ff,ans=0,dfs(a,b,c,d,e,f,0);
		cout<<(ans?"Yes":"No");
		if(T)cout<<endl;
	}
    return 0;
}
