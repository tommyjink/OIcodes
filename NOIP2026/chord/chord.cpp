#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int INF=1e18;
int x,y;
int gcd(int x,int y)
{
	return y==0?x:gcd(y,x%y);
}
int lca(int x,int y)
{
	return x/gcd(x,y)*y;
}
int cal(int d)
{
	if(x%d==0&&y%d==0)return lca(x,y);
	int xx=x+(d-(x%d));
	int yy=y+(d-(y%d));
	return lca(xx,yy);
}
void solve()
{
	cin>>x>>y;
	if(x==y)
	{
		cout<<x<<endl;
		return;
	}
	int c=abs(x-y),ans=INF;
	for(int i=1;i*i<=c;i++)
	{
		if(c%i==0)
			ans=min(ans,cal(i)),
			ans=min(ans,cal(c/i));
	}
	cout<<ans<<endl;
}
signed main()
{
	freopen("chord.in","r",stdin);
	freopen("chord.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)solve();
	return 0;
}
/*
0 4
1 1
1000 1
4 13
999 1000


0 7
5 11
9 9
8 3
3 8
4 13
999999999 1000000000
398999 1198999
*/


