#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=5005;
int n,p,a[N];
int tag[N],id[N];
int qpow(int x,int y)
{
	while(y)
	{
		if(y&1)res=res*x;
		x=x*x;
		y>>=1;
	}
	return res;
}
void solve()
{
	cin>>n>>p;
	for(int i=1;i<=3;i++)
		cin>>a[i],id[i]=i;
	cout<<qpow(p,3)<<endl;
}
signed main()
{
	freopen("bird.in","r",stdin);
	freopen("bird.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)solve();
	return 0;
}


