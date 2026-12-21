#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=100;
int t,c2[N][N],c3[N][N],cnt[N][N],z[N][N],n;
vector<int>id[N][N];
struct sss{int x,cnt2,cnt3;}a[N*N*N];
void work(int &x,int &y,int &z){
	while(x%2==0)y++,x/=2;
	while(x%3==0)z++,x/=3;
}
int chu3(int x){
	if(x<0)return x/3;
	else return (x+2)/3;
}
struct ot{int op,a,b,c;};
main(){
	cin>>t;while(t--){
		cin>>n;int w=1,sum=0;
		for(int i=1;i<=n;i++)cin>>a[i].x,sum+=a[i].x,a[i].cnt2=a[i].cnt3=0;
		int ss=sum,p=0,q=0;
		work(ss,p,q);
		for(int i=0;i<=p;i++)for(int j=0;j<=q;j++)id[i][j].clear(),c2[i][j]=c3[i][j]=z[i][j]=0;
		for(int i=1;i<=n;i++){
			work(a[i].x,a[i].cnt2,a[i].cnt3);
			if(a[i].x!=ss||a[i].cnt2>p||a[i].cnt3>q)w=0;
			else id[a[i].cnt2][a[i].cnt3].push_back(i);
		}if(!w){
			cout<<"No\n";
			continue;
		}
		for(int i=0;i<=p;i++)for(int j=0;j<=q;j++){
			int k=id[i][j].size();
			if(i)k+=c2[i-1][j];
			if(j)k+=c3[i][j-1];
			if(i==p&&j==q){
				if(k!=1)w=0;
			}else if(i==p){
				if(k%3)w=0;
				else c3[i][j]=k/3;
			}else if(j==q){
				if(k%2)w=0;
				else c2[i][j]=k/2;
			}else{
				c2[i][j]=(2*k%3+3)%3;
				c3[i][j]=(k-2*c2[i][j])/3;
			}
		}if(!w){
			cout<<"No\n";
			continue;
		}
		//c2+c3
		for(int i=p-1;i>=0;i--)for(int j=0;j<q;j++){
			z[i][j]=max(chu3((j?z[i][j-1]:0)-c2[i][j]),2*((i!=p-1)?z[i+1][j]:0)-c3[i+1][j]);
		}
		for(int i=0;i<=p;i++)for(int j=0;j<=q;j++){
			if(i<p)c2[i][j]+=3*(j<q?z[i][j]:0)-(j?z[i][j-1]:0);
			if(j<q)c3[i][j]+=-2*(i<p?z[i][j]:0)+(i?z[i-1][j]:0);
			if((i<p&&(c2[i][j]<0||c2[i][j]>n))||(j<q&&(c3[i][j]<0||c3[i][j]>n)))w=0;
		}if(!w){
			cout<<"No\n";
			continue;
		}
		vector<ot>ans;
		for(int i=0;i<=p;i++)for(int j=0;j<=q;j++){
			if(i==p&&q==j){
				if(id[i][j].size()!=1)w=0;
				break;
			}
			if(id[i][j].size()!=2*c2[i][j]+3*c3[i][j]){
				w=0;break;
			}for(int tot=1;tot<=c2[i][j];tot++){
				int num1=id[i][j].back();id[i][j].pop_back();
				int num2=id[i][j].back();id[i][j].pop_back();
				ans.push_back({2,num1,num2,0});
				id[i+1][j].push_back(min(num1,num2));
			}for(int tot=1;tot<=c3[i][j];tot++){
				int num1=id[i][j].back();id[i][j].pop_back();
				int num2=id[i][j].back();id[i][j].pop_back();
				int num3=id[i][j].back();id[i][j].pop_back();
				ans.push_back({3,num1,num2,num3});
				id[i][j+1].push_back(min(num3,min(num1,num2)));
			}
		}if(!w){
			cout<<"No\n";
			continue;
		}cout<<"Yes\n"<<ans.size()<<"\n";
		for(auto xx:ans){
			if(xx.op==2)cout<<2<<" "<<xx.a<<" "<<xx.b<<"\n";
			else cout<<3<<" "<<xx.a<<" "<<xx.b<<" "<<xx.c<<"\n";
		}
	}
}