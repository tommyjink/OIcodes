#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=1e5+10,P=998244353;
int n,k,deg[N],f[N],sum[N];
vector<int> g[N];
void solve1()
{
    f[0]=1;
    for(int i=1;i<=n;i++)
    {
        f[i]=f[i-1];
        if(i>=k+2)f[i]++;
        if(i>=2*k+2)f[i]+=sum[i-2*k-2];
        f[i]%=P;
        sum[i]=(sum[i-1]+f[i])%P;
    }
    int ans=f[n]+1;
    if(n>=k+2)ans+=sum[n-k-1];
    cout<<ans%P<<endl;
}
int s[20];
bool vis[1<<18];
int dfs(int x,int fa,int d)
{
    int res=1<<(x-1);
    if(d==k)return res;
    for(int v:g[x])
    {
        if(v==fa)continue;
        res|=dfs(v,x,d+1);
    }
    return res;
}
void solve2()
{
    if(n>18)return;
    for(int i=1;i<=n;i++)
        s[i]=dfs(i,0,0);
    int ans=0;
    for(int i=0;i<(1<<n);i++)
    {
        int t=0;
        for(int j=1;j<=n;j++)
            if(i>>(j-1)&1)t|=s[j];
        if(!vis[t])ans++,vis[t]=1;
    }
    cout<<ans<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>k;
    for(int i=1;i<=n-1;i++)
    {
        int x,y;
        cin>>x>>y;
        g[x].push_back(y);
        g[y].push_back(x);
        deg[x]++;
        deg[y]++;
    }
    int cnt1=0,cnt2=0;
    for(int i=1;i<=n;i++)
    {
        if(deg[i]==1)cnt1++;
        if(deg[i]==2)cnt2++;
    }
    if(cnt1==2&&cnt1+cnt2==n)
        solve1();
    else solve2();
    return 0;
}