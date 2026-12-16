#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define pii pair<int,int>
using namespace std;
const int N=5e5+10,M=30000005,INF=1e13;
int n,k,a[N],v[N];
int f[M],g[M];
vector<int> e[N];
int c(int x,int t)
{
    return x*(k+1)+t+1;
}
void dfs(int x)
{
    // cout<<x<<"!!!"<<endl;
    for(int y:e[x])
    {
        deque<pii> q;
        for(int t=0;t<=k;t++)
        {
            int now=f[c(x,t)]+(1-t)*v[y];
            while(!q.empty()&&q.front().first<t-a[y]+1)q.pop_front();
            while(!q.empty()&&q.back().second<now)q.pop_back();
            q.push_back({t,now});
            f[c(y,t)]=q.front().second+t*v[y];
        }
        q.clear();
        for(int t=0;t<=k;t++)
        {
            int now=g[c(x,t)]-t*v[y];
            while(!q.empty()&&q.front().first<t-a[y])q.pop_front();
            if(!q.empty())g[c(y,t)]=q.front().second+t*v[y];
            while(!q.empty()&&q.back().second<now)q.pop_back();
            q.push_back({t,now});
        }
        // for(int j=0;j<=k;j++)
        //     printf("f[%lld][%lld]=%lld,g=%lld\n",x,j,f[c(x,j)],g[c(x,j)]);
        dfs(y);
        for(int t=1;t<=k;t++)
            f[c(x,t)]=max(f[c(x,t)],f[c(y,t-1)]);
        for(int t=0;t<=k;t++)
            g[c(x,t)]=max({g[c(x,t)],f[c(y,t)],g[c(y,t)]});
        // for(int j=0;j<=k;j++)
        //     printf(".f[%lld][%lld]=%lld,g=%lld\n",x,j,f[c(x,j)],g[c(x,j)]);
    }
}
void solve()
{
    cin>>n>>k;
    for(int i=1;i<=n;i++)
        e[i].clear();
    for(int i=0;i<=(n+1)*(k+1);i++)
        f[i]=g[i]=-INF;
    for(int i=1;i<=n;i++)
    {
        int fa;
        cin>>fa>>a[i]>>v[i];
        if(fa)e[fa].push_back(i);
    } 
    for(int i=0;i<=min(a[1]-1,k-1);i++)
        f[c(1,i)]=(i+1)*v[1];
    dfs(1);
    int ans=-INF;
    for(int i=0;i<=k;i++)
        ans=max({ans,g[c(1,i)],f[c(1,i)]});
    cout<<ans<<endl;
}
signed main()
{
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}