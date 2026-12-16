#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define pii pair<int,int>
using namespace std;
const int N=5e5+10,M=25000005;
int n,k,a[N],v[N];
int f[M],g[M];
vector<int> e[N];
int c(int x,int t)
{
    return x*k+t+1;
}
void dfs(int x)
{
    for(int y:e[x])
    {
        deque<int> q;
        for(int t=0;t<=k;t++)
        {
            int now=f[c(x,t)]+(1-t)*v[y];
        }
    }
}
void solve()
{
    cin>>n>>k;
    for(int i=1;i<=n;i++)
        e[i].clear();
    for(int i=0;i<=k;i++)
        f[i]=g[i]=0;
    for(int i=1;i<=n;i++)
    {
        int fa;
        cin>>fa>>a[i]>>v[i];
        if(fa)e[fa].push_back(i);
    } 

}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}