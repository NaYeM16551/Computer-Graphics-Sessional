
#include <bits/stdc++.h>
#include "math.cpp"
#include "modeling_stage.cpp"
#include "view_stage.cpp"
#include "projection_stage.cpp"
#include "rasterization_stage.cpp"
using namespace std;
int main()
{

    ifstream fin("scene.txt");
    ofstream fout("stage1.txt");

    if (!fin || !fout)
    {
        cerr << "File error";
        return 1;
    }

    Point3D eye, look, up;
    fin >> eye >> look >> up;

    flt fovY, aspectRatio, near, far;
    fin >> fovY >> aspectRatio >> near >> far;

    // stage 1: Modeling Transform Stage
    runModelingTransformStage(fin, fout);

    fin.close();
    fout.close();

    fin.open("stage1.txt");
    fout.open("stage2.txt");
    if (!fin || !fout)
    {
        cerr << "File error";
        return 1;
    }

    // stage 2: View Transform Stage
    runViewTransformStage(eye, look, up, fin, fout);
    fin.close();
    fout.close();



    fin.open("stage2.txt");
    fout.open("stage3.txt");
    if (!fin || !fout)
    {
        cerr << "File error";
        return 1;
    }

    // stage 3: Projection Transform Stage
    runProjectionTransformStage(fin, fout, fovY, aspectRatio, near, far);

    fin.close();
    fout.close();
    

    string stage3File = "stage3.txt";
    string configFile = "config.txt";
    string zBufferFile= "z_buffer.txt";
    string outputImageFile="out.bmp";
    
    //stage-04 : clipping and scan conversion using z-buffer
    runRasterizationStage(configFile,stage3File,zBufferFile,outputImageFile);

    return 0;
}
