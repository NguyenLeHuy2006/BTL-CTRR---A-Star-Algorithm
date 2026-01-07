#include "Algo.h"

void buildWeightMatrix(int maze[100][100], int m, int n, double weightMatrix[100][100])
{
   int so=m*n;
    const int hang[8]={-1, 1, 0, 0, -1, -1, 1, 1};
    const int cot[8]={0, 0, -1, 1, -1, 1, -1, 1};
    const double moveCost[8]={1.0, 1.0, 1.0, 1.0, 1.5, 1.5, 1.5, 1.5};
    for (int i=0;i<so;i++) {
        for (int j=0;j<so;j++) {
            weightMatrix[i][j]=0;
        }
    }
    for (int a=0;a<m;a++) {
        for (int b=0;b<n;b++) {
            if (maze[a][b]==1) continue;
            int u=a*n+b;
            for (int i=0;i<8;i++) {
                int na=a+hang[i];
                int nb=b+cot[i];
                if (na>=0 && na<m && nb>=0 && nb<n) {
                    if (maze[na][nb]==0) {
                        int v=na*n+nb; 
                        weightMatrix[u][v]=moveCost[i];
                    }
                }
            }
        }
    }
}

double manhattan(int x1, int y1, int x2, int y2)
{
    return std::abs(x1-x2) + std::abs(y1-y2);
}

PathNode *findPathInMaze2(int maze[100][100], int m, int n, int startX,
                          int startY, int goalX, int goalY, double weightMatrix[100][100])
{
    buildWeightMatrix(maze, m, n, weightMatrix);
    int so = m * n;
    int nodebatdau=startX*n+startY;
    int nodedich=goalX*n+goalY;
    double tinhg[100];
    double tinhf[100];
    int duongdi[100];
    bool datham[100];
    const double vocuc=1e9; 
    for (int i=0;i<so;i++) {
        tinhg[i]=vocuc;
        tinhf[i]=vocuc;
        duongdi[i]=-1;
        datham[i]=false;
    }
    tinhg[nodebatdau]=0;
    tinhf[nodebatdau]=manhattan(startX, startY, goalX, goalY);
    while (true) {
        double minf=vocuc;
        int u=-1;
        for (int i=0;i<so;i++) {
            if (!datham[i] && tinhf[i]<minf) {
                minf=tinhf[i];
                u=i;
            }
        }
        if (u==-1) return nullptr; 
        if (u==nodedich) break;    
        datham[u]=true;
        for (int v=0;v<so;v++) {
            if (weightMatrix[u][v]>0 && !datham[v]) {
                double gnhap=tinhg[u]+weightMatrix[u][v];

                if (gnhap<tinhg[v]) {
                    duongdi[v]=u;
                    tinhg[v]=gnhap;
                    int va=v/n;
                    int vb=v%n;
                    tinhf[v]=tinhg[v]+manhattan(va, vb, goalX, goalY);
                }
            }
        }
    }
    if (tinhg[nodedich]>=vocuc) return nullptr;
    PathNode *head = nullptr;
    int cu=nodedich;
    while (cu!=-1)
    {
        int a=cu/n;
        int b=cu%n;
        PathNode *notemoi = new PathNode();
        notemoi->name ="("+to_string(a)+", "+to_string(b)+")";
        notemoi->g=tinhg[cu];
        notemoi->f=tinhf[cu];
        notemoi->h=notemoi->f - notemoi->g; 
        notemoi->next = head;
        head = notemoi;
        cu= duongdi[cu];
    }
    return head;
}