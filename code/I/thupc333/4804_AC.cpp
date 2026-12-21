#include<bits/stdc++.h>

#define len(G) (LL)(G).size()
#define all(G) (G).begin(),(G).end()
#define ar(n) array<LL,n>

using namespace std;

using LL=long long;
using i128=__int128;
using ar=array<LL,2>;
using Poly=vector<LL>;

template<class T>
using ilist=initializer_list<T>;

mt19937_64 rnd(random_device{}());

// constexpr LL N=;

ar p[3],q[3];

template<class T>
inline void read(T &x)
{
	x=0;int w=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')w=-1;	c=getchar();}
	while(isdigit(c)){x=x*10+(c^'0');	c=getchar();}
	if(w==-1)	x=-x;
}
template<class T,class... Args>
inline void read(T &x,Args &...args)
{
	read(x),read(args...);
}

ar operator -(const ar &A,const ar &B)
{
	return ar{A[0]-B[0],A[1]-B[1]};
}

LL cross(const ar &A,const ar &B)
{
	return A[0]*B[1]-A[1]*B[0];
}

void solve()
{
	for(auto &[x,y]:p)
		read(x,y);
	for(auto &[x,y]:q)
		read(x,y);
	
	vector<ar> A={p[1]-p[0],p[2]-p[1],p[0]-p[2]};
	vector<ar> B={q[1]-q[0],q[2]-q[1],q[0]-q[2]};
	
	multiset<ar> S(all(A)),T(all(B));
	
	if(S!=T)
	{
		puts("No");
		return;
	}

	ar d=q[0]-p[0];
	ar u=A[0]-A[2],v=A[1]-A[2];
	LL D=cross(u,v);
	
	printf("%s\n",cross(d,v)%D==0 && cross(u,d)%D==0?"Yes":"No");
}

int main()
{
	LL T;
	read(T);
	while(T--)	solve();
	return 0;
}