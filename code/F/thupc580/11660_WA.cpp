#include<bits/stdc++.h>
using namespace std;
const int inf=200001;
int t,n,mx,my,zx,zy,z[70][70];
long long a,f,s,l[70][70],p2[70],p3[70];
vector<int>q[70][70],an[2],anss[3],op;
void init(){
	cin>>n;
	zx=zy=mx=my=f=s=0;
	op.clear();
	an[0].clear();
	an[1].clear();
	anss[0].clear();
	anss[1].clear();
	anss[2].clear();
	for(int i=0;i<70;i++){
		for(int j=0;j<70;j++){
			q[i][j].clear();
			z[i][j]=l[i][j]=0;
		}
	}
	for(int i=1;i<=n;i++){
		cin>>a;
		int x=0,y=0;
		long long ss=1;
		while(a%2==0){
			a/=2;
			x++;
		}
		while(a%3==0){
			a/=3;
			y++;
		}
		if(!f){
			f=a;
		}
		else{
			if(a!=f){
				f=-1;
			}
		}
		l[x][y]++;
		q[x][y].push_back(i);
		while(x--){
			ss*=2;
		}
		while(y--){
			ss*=3;
		}
		s+=ss;
	}
	while(s%2==0){
		s/=2;
		mx++;
	}
	while(s%3==0){
		s/=3;
		my++;
	}
}
int add(int f,int x,int y,int z){
	int a[3];
	a[0]=x;
	a[1]=y;
	a[2]=z;
	sort(a,a+3);
	op.push_back(f);
	if(f==2){
		an[0].push_back(a[0]);
		an[1].push_back(a[1]);
	}
	else{
		anss[0].push_back(a[0]);
		anss[1].push_back(a[1]);
		anss[2].push_back(a[2]);
	}
	return a[0];
}
signed main(){
	p2[0]=p3[0]=1;
	for(int i=1;i<61;i++){
		p2[i]=p2[i-1]*2;
	}
	for(int i=1;i<40;i++){
		p3[i]=p3[i-1]*3;
	}
	cin>>t;
	while(t--){
		init();
		if(f==-1||s!=1){
			cout<<"No"<<endl;
			continue;
		}
		bool ans=1;
		for(int i=0;i<min(mx,my);i++){
			long long ms=-1,k;
			for(int j=mx;j>=i;j--){
				if(ms==-1){
					if(l[j][i]%3){
						ms=p2[j]*(3-l[j][i]%3);
						k=j;
					}
					for(;z[j][i]<l[j][i]/3*3;z[j][i]+=3){
						q[j][i+1].push_back(add(3,q[j][i][z[j][i]],q[j][i][z[j][i]+1],q[j][i][z[j][i]+2]));
					}
					l[j][i+1]+=l[j][i]/3;
					l[j][i]%=3;
				}
				else{
					if(l[j][i]*p2[j]>=ms){
						l[j][i]-=ms/p2[j];
						ms=-1;
						int r=l[j][i]%3;
						for(;z[j][i]<q[j][i].size()-r;z[j][i]+=2){
							q[j+1][i].push_back(add(2,q[j][i][z[j][i]],q[j][i][z[j][i]+1],inf));
						}
						for(int w=j+1;w<k;w++){
							for(;z[w][i]<q[w][i].size();z[w][i]+=2){
								q[w+1][i].push_back(add(2,q[w][i][z[w][i]],q[w][i][z[w][i]+1],inf));
							}
						}
						l[k][i+1]++;
						q[k][i+1].push_back(add(3,q[k][i][z[k][i]],q[k][i][z[k][i]+1],q[k][i][z[k][i]+2]));
						if(l[j][i]%3){
							ms=p2[j]*(3-l[j][i]%3);
							k=j;
						}
						for(int w=z[j][i]+l[j][i]/3*3;z[j][i]<w;z[j][i]+=3){
							q[j][i+1].push_back(add(3,q[j][i][z[j][i]],q[j][i][z[j][i]+1],q[j][i][z[j][i]+2]));
						}
						l[j][i+1]+=l[j][i]/3;
						l[j][i]%=3;
					}
					else{
						ms-=p2[j]*l[j][i];
						l[j][i]=0;
					}
				}
			}
			if(ms!=-1){
				ans=0;
				break;
			}
			for(int j=my;j>=i;j--){
				if(ms==-1){
					if(l[i][j]%2){
						ms=p3[j]*(2-l[i][j]%2);
						k=j;
					}
					for(;z[i][j]<l[i][j]/2*2;z[i][j]+=2){
						q[i+1][j].push_back(add(2,q[i][j][z[i][j]],q[i][j][z[i][j]+1],inf));
					}
					l[i+1][j]+=l[i][j]/2;
					l[i][j]%=2;
				}
				else{
					if(l[i][j]*p3[j]>=ms){
						l[i][j]-=ms/p3[j];
						ms=-1;
						int r=l[i][j]%2;
						for(;z[i][j]<q[i][j].size()-r;z[i][j]+=3){
							q[i][j+1].push_back(add(3,q[i][j][z[i][j]],q[i][j][z[i][j]+1],q[i][j][z[i][j]+2]));
						}
						for(int w=j+1;w<k;w++){
							for(;z[i][w]<q[i][w].size();z[i][w]+=3){
								q[i][w+1].push_back(add(3,q[i][w][z[i][w]],q[i][w][z[i][w]+1],q[i][w][z[i][w]+2]));
							}
						}
						l[i+1][k]++;
						q[i+1][k].push_back(add(2,q[i][k][z[i][k]],q[i][k][z[i][k]+1],inf));
						if(l[i][j]%2){
							ms=p3[j]*(2-l[i][j]%2);
							k=j;
						}
						for(int w=z[i][j]+l[i][j]/2*2;z[i][j]<w;z[i][j]+=2){
							q[i+1][j].push_back(add(2,q[i][j][z[i][j]],q[i][j][z[i][j]+1],inf));
						}
						l[i+1][j]+=l[i][j]/2;
						l[i][j]%=2;
					}
					else{
						ms-=p3[j]*l[i][j];
						l[i][j]=0;
					}
				}
			}
			if(ms!=-1||l[i][i]%6){
				ans=0;
				break;
			}
			l[i+1][i+1]+=l[i][i]/6;
			for(;z[i][i]<q[i][i].size()/2*2;z[i][i]+=2){
				q[i+1][i].push_back(add(2,q[i][i][z[i][i]],q[i][i][z[i][i]+1],inf));
			}
			for(;z[i+1][i]<q[i+1][i].size()/3*3;z[i+1][i]+=3){
				q[i+1][i+1].push_back(add(3,q[i+1][i][z[i+1][i]],q[i+1][i][z[i+1][i]+1],q[i+1][i][z[i+1][i]+2]));
			}
		}
		if(mx<my){
			for(int i=mx;i<my;i++){
				if(l[mx][i]%3){
					ans=0;
					break;
				}
				l[mx][i+1]+=l[mx][i]/3;
				for(;z[mx][i]<q[mx][i].size();z[mx][i]+=3){
					q[mx][i+1].push_back(add(3,q[mx][i][z[mx][i]],q[mx][i][z[mx][i]+1],q[mx][i][z[mx][i]+2]));
				}
			}
		}
		else if(my<mx){
			for(int i=my;i<mx;i++){
				if(l[i][my]%2){
					ans=0;
					break;
				}
				l[i+1][my]+=l[i][my]/2;
				for(;z[i][my]<q[i][my].size();z[i][my]+=2){
					q[i+1][my].push_back(add(2,q[i][my][z[i][my]],q[i][my][z[i][my]+1],inf));
				}
			}
		}
		if(ans){
			cout<<"Yes"<<endl;
			for(int i=0;i<op.size();i++){
				cout<<op[i]<<" ";
				if(op[i]==2){
					cout<<an[0][zx]<<" "<<an[1][zx];
					zx++;
				}
				else{
					cout<<anss[0][zy]<<" "<<anss[1][zy]<<" "<<anss[2][zy];
					zy++;
				}
				cout<<endl;
			}
		}
		else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}
//(☆▽☆)