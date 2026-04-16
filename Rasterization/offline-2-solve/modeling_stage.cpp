// ===============================
// File: modeling_stage.cpp
// ===============================
#include <fstream>
#include <iostream>
#include "transform_stack.cpp"

void runModelingTransformStage(std::ifstream &fin, std::ofstream &fout)
{
    if (!fin || !fout)
    {
        std::cerr << "File error";
        return;
    }
    TransformationStack ts;
    std::string cmd;
    while (true)
    {
        fin >> cmd;
        if (cmd == "triangle")
        {
            for (int i = 0; i < 3; ++i)
            {
                flt x, y, z;
                fin >> x >> y >> z;
                auto p = ts.top().multiplyPoint({x, y, z});
                Point3D p3d(p.x, p.y, p.z);
                fout << p3d << std::endl;
            }
            fout << std::endl; // Print a newline after each triangle
        }
        else if (cmd == "translate")
        {
            flt tx, ty, tz;
            fin >> tx >> ty >> tz;
            ts.apply(Matrix4x4::createTranslation(tx, ty, tz));
        }
        else if (cmd == "scale")
        {
            flt sx, sy, sz;
            fin >> sx >> sy >> sz;
            ts.apply(Matrix4x4::createScale(sx, sy, sz));
        }
        else if (cmd == "rotate")
        {
            flt ang, ax, ay, az;
            fin >> ang >> ax >> ay >> az;
            ts.apply(Matrix4x4::createRotation(ang, ax, ay, az));
        }
        else if (cmd == "push")
        {
            ts.push();
        }
        else if (cmd == "pop")
        {
            ts.pop();
        }
        else if (cmd == "end")
        {
            break;
        }
    }
}