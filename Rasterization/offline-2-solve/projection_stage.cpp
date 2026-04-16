#include <fstream>
#include <iostream>
#include "math.cpp"
using namespace std;
void runProjectionTransformStage(ifstream &fin, ofstream &fout, flt fovY, flt aspect, flt nearP, flt farP)
{

    // Build projection matrix
    Matrix4x4 V = Matrix4x4::createPerspective(fovY, aspect, nearP, farP);

    // Transform stage2 points
    Point3D p;
    while (true)
    {
        bool triangle_ok = true;
        for (int i = 0; i < 3; ++i)
        {
            if (!(fin >> p))
            {
                triangle_ok = false; // If failed to read a point, this is the end
                break;
            }
            Vector3 v(p.x, p.y, p.z);
            Vector3 tv = V.multiplyPoint(v);
            Point3D tp(tv.x, tv.y, tv.z);
            fout << tp << "\n";
        }
        if (!triangle_ok)
            break;
        fout << endl; // Print extra newline after every complete triangle
    }
}
