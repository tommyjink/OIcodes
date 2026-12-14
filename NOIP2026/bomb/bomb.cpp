#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=4e5+10,INF=1e18;
int n,q,fa[N],tag[N];
int a[N],b[N],c[N];
vector<int> g[N];
int getfa(int x){
	return x==fa[x]?x:(fa[x]=getfa(fa[x]));
}
void merge(int x,int y)
{
	x=getfa(x);
	y=getfa(y);
	if(x==y)return;
	fa[x]=y;
}
void dfs1(int x,int fa)
{
	for(int v:g[x])
	{
		if(v==fa)continue;
		dfs1(v,x);
	}
	if(tag[x])c[x]=0;
	else
	{
		int mx=0,cmx=0;
		for(int v:g[x])
		{
			if(v==fa)continue;
			if(!mx||c[v]>c[mx])mx=v;	
		}	
		for(int v:g[x])
		{
			if(v==fa||v==mx)continue;
			if(!cmx||c[v]>c[cmx])cmx=v;
		}
		c[x]=min(b[x],a[x]+c[mx]+c[cmx]);
	}
	
}
void solve1()
{
	cin>>n>>q;
	for(int i=1;i<=n;i++)
		cin>>a[i]>>b[i];
	for(int i=1;i<=n-1;i++)
	{
		int x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	while(q--)
	{
		int w,r,ans=INF;
		cin>>w>>r;
		for(int i=0;i<(1<<n);i++)
		{
			for(int j=1;j<=n;j++)
				fa[j]=j;
			int cnt=0,cnt1=0;
			for(int j=1;j<=n;j++)
			{
				if(i&(1<<(j-1)))
				{
					cnt++;
					tag[j]=true;
					for(int v:g[j])
						merge(j,v);
				}
				else tag[j]=false;
			}
			for(int j=1;j<=n;j++)
				if(fa[j]==j)cnt1++;
			if(cnt-1>w+r||cnt1-1>r)continue;
			dfs1(1,0);
			int mx=0;
			for(int j=1;j<=n;j++)
				mx=max(mx,c[j]);
//			cout<<i<<":"<<mx<<endl;
			ans=min(ans,mx);
		}
		cout<<ans<<" ";
	}
}
void solveC()
{
	
}
signed main()
{
	freopen("bomb.in","r",stdin);
	freopen("bomb.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)solve1();
//	while(t--)
//	{
//		if(c==1||c==2)solve1();
//		else solveC();
//		if(c==6||c==11||c==12||c==19||c==20||c==21)solve2();	
//	}
	return 0;
}
/*

0 1
5 4
2 5
2 5
2 5
2 5
2 5
1 2
1 3
1 4
1 5
0 0
4 0
4 1
4 2

2 2 2 0



0 1
5 1
2 5
2 5
2 5
2 5
2 5
1 2
1 3
1 4
1 5
4 0

2
*/


