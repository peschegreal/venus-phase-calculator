#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define rad(X) ((X) * PI / 180.0)

#define LD rad(46.3)

double getdis(double px, double py, double sx, double sy);
int getk(double d, double* r);
double dek(double k);
int help();

int main(int n, char **arg)
{
    int ret;
    
    double pl_x, pl_y, sun_x, sun_y;
    double dist;
    double k;
    double mk[2];
    
    if (n != 2)
    {
        puts("input error");
        help();
    }
    
    if (arg[1][1] == 'n')
    {
        double a,b,c;
        int flag;
        
        printf("sun x(h/f/s) = "); scanf("%lf/%lf/%lf", &a, &b, &c);
        sun_x = (a + b/60. + c/3600.) * 15;
        
        printf("sun y(°/'/\") = "); scanf("%lf/%lf/%lf", &a, &b, &c);
        flag = a>0 ? 1 : (a*=(-1), -1);
        sun_y = (a + b/60. + c/3600.)*flag;
        
        printf("pl x(h/f/s) = "); scanf("%lf/%lf/%lf", &a, &b, &c);
        pl_x = (a + b/60. + c/3600.) * 15;
        
        printf("pl y(°/'/\") = "); scanf("%lf/%lf/%lf", &a, &b, &c);
        flag = a>0 ? 1 : (a*=(-1), -1);
        pl_y = (a + b/60. + c/3600.)*flag;
        
        dist = getdis(pl_x, pl_y, sun_x, sun_y);
        printf("B = %lf\n", dist);
        
        ret = getk(dist, mk);
        
        if (ret) printf("k = %lf or %lf\n", mk[0], mk[1]);
        else printf("k = %lf\n", mk[0]);
    }else
    if (arg[1][1] == 'p')
    {
        printf("sun x = "); scanf("%lf", &sun_x);
        printf("sun y = "); scanf("%lf", &sun_y);
        printf("pl x = "); scanf("%lf", &pl_x);
        printf("pl y = "); scanf("%lf", &pl_y);
        
        dist = getdis(pl_x, pl_y, sun_x, sun_y);
        printf("B = %lf\n", dist);
        
        ret = getk(dist, mk);
        
        if (ret) printf("k = %lf or %lf\n", mk[0], mk[1]);
        else printf("k = %lf\n", mk[0]);
    } else
    if (arg[1][1] == 'd')
    {
        printf("dist = ");
        scanf("%lf", &dist);
        
        ret = getk(dist, mk);
        
        if (ret) printf("k = %lf or %lf\n", mk[0], mk[1]);
        else printf("k = %lf\n", mk[0]);
    }else
    if (arg[1][1] == 'k')
    {
        printf("k = ");
        scanf("%lf", &k);
        
        printf("B = %lf\n", dek(k));
    }else
    if (arg[1][1] == 'v')
    {
        help();
    }else
    {
        puts("input error");
        help();
    }
    
    return 0;
}

double getdis(double px, double py, double sx, double sy)        //by ds
{
    double a1 = rad(px), d1 = rad(py);
    double a2 = rad(sx), d2 = rad(sy);
    double da = a2 - a1, dd = d2 - d1;
    double h = sin(dd/2)*sin(dd/2)
             + cos(d1)*cos(d2)*sin(da/2)*sin(da/2);
    if (h > 1.0) h = 1.0;
    return 2.0 * asin(sqrt(h)) * 180.0 / PI;
}

int getk(double d, double* r)
{
    d = rad(d);
    
    double x = sin(d);
    x*=x;
    x=x/(sin(LD)*sin(LD));
    x=sqrt(1-x);
    
    r[0] = (1+x)/2;
    r[1] = (1-x)/2;
    
    return x ? 1 : 0;
}

double dek(double k)
{
    double x = 2*sin(LD);
    x*=sqrt(k*(1-k));
    
    return asin(x)*180.0/PI;
}

int help()
{
    puts("金星相位分析器v1.1 by pesche");
    puts("根据赤经赤纬或者金星太阳的距离角，来推导出金星的亮面占比");
    puts("或者根据金星的亮面占比，推导出距离角");
    puts("jwwx -n/-p/-d/-k/-v");
    puts("n&p是经纬度,d是距离角,k是亮面占比");
    puts("输出B是金日距离角，k是两面占比");
    puts("输出k可能有两个值，较大的值表示在地球与太阳对侧，较小的是同侧");
    
    return 0;
}