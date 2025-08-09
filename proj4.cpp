#include "io.h"
#include <iostream>
#include <fstream>

using namespace std;
#define MAX std::numeric_limits<double>::max()

void laplacianTransform(std::vector<Eigen::Vector3d>& pts, const std::vector<Tri> &triangles, double stepsize, int nIter){
    int numVert = pts.size();
    int numTri = triangles.size();
    for(int i = 0; i < nIter; i++){
      std::vector<Eigen::Vector3d> laplacian(numVert, Eigen::Vector3d::Zero());
      std::vector<double> m(numVert, 0.0);
  
      for(int j = 0; j < numTri; j++){
        int v0 = triangles[j][0];
        int v1 = triangles[j][1];
        int v2 = triangles[j][2];
  
  
        laplacian[v0] += pts[v1] - pts[v0];
        laplacian[v1] += pts[v0] - pts[v1];
        m[v0] += 1.0;
        m[v1] += 1.0;
  
        laplacian[v1] += pts[v2] - pts[v1];
        laplacian[v2] += pts[v1] - pts[v2];
        m[v1] += 1.0;
        m[v2] += 1.0;
  
        laplacian[v2] += pts[v0] - pts[v2];
        laplacian[v0] += pts[v2] - pts[v0];
        m[v2] += 1.0;
        m[v0] += 1.0;
      }
      for (int k = 0; k < numVert; k++) {
        if (m[k] > 0) {
          pts[k] += stepsize * (laplacian[k] / m[k]);
        }
      }
    }
}


int main(int argc, char* argv[]){
    std::vector<Eigen::Vector3d> pts;
    std::vector<Tri> triangles;
    readObjFile(argv[1], pts, triangles);

    laplacianTransform(pts, triangles, stod(argv[3]), stoi(argv[4]));

    writeObjFile(argv[2], pts, triangles);

    return 0;
}