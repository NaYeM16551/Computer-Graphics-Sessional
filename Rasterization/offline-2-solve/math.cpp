#pragma once

#include <bits/stdc++.h>
using namespace std;

// Simple 3D vector class
typedef double flt;
const flt EPS = 1e-6f;
#define PI 2*acos(0.0)

struct Point3D
{
    flt x, y, z;
    Point3D() : x(0), y(0), z(0) {}
    Point3D(flt x_, flt y_, flt z_) : x(x_), y(y_), z(z_) {}



    double operator *(Point3D b)  {return x*b.x+y*b.y+z*b.z;}
	Point3D operator ^(Point3D b)  {return Point3D(y*b.z-z*b.y, z*b.x-x*b.z, x*b.y-y*b.x);}
    Point3D operator +(Point3D b)  {return Point3D(x+b.x,y+b.y, z+b.z);}
    Point3D operator -(Point3D b)  {return Point3D(x-b.x,y-b.y, z-b.z);}
	Point3D operator *(double b)  {return Point3D(x*b,y*b, z*b);}
	Point3D operator /(double b)  {return Point3D(x/b,y/b, z/b);}

    // streams
    friend ostream &operator<<(ostream &out, Point3D p)
    {
        out << "(" << p.x << "," << p.y << "," << p.z << ")";
        return out;
    }

    friend istream &operator>>(istream &in, Point3D &p)
    {
        in >> p.x >> p.y >> p.z;
        return in;
    }

    friend ofstream &operator<<(ofstream &output, Point3D &p)
    {
        // fabs(p.x) < EPS ? p.x = 0 : p.x;
        // fabs(p.y) < EPS ? p.y = 0 : p.y;
        // fabs(p.z) < EPS ? p.z = 0 : p.z;
        output << fixed << setprecision(7) << p.x << " " << p.y << " " << p.z;
        return output;
    }
};


/**
 * @brief Triangle
 * 
 */

struct Triangle{
    Point3D points[3];
    int rgb[3];

    Triangle()
    {
        rgb[0] = rand()%255+1;
        rgb[1] = rand()%255+1;
        rgb[2] = rand()%255+1;
    } 

    Triangle(Point3D p1, Point3D p2, Point3D p3)
    {
        points[0] = p1;
        points[1] = p2;
        points[2] = p3;
        rgb[0] = rand()%255+1;
        rgb[1] = rand()%255+1;
        rgb[2] = rand()%255+1;
    }

    
};


struct Vector3
{
    flt x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    Vector3(flt x_, flt y_, flt z_) : x(x_), y(y_), z(z_) {}

    // Vector addition & subtraction
    Vector3 operator+(const Vector3 &o) const { return Vector3(x + o.x, y + o.y, z + o.z); }
    Vector3 operator-(const Vector3 &o) const { return Vector3(x - o.x, y - o.y, z - o.z); }

    // Scalar multiply / divide
    Vector3 operator*(flt s) const { return Vector3(x * s, y * s, z * s); }
    Vector3 operator/(flt s) const { return Vector3(x / s, y / s, z / s); }

    // Dot product
    flt dot(const Vector3 &o) const { return x * o.x + y * o.y + z * o.z; }

    // Cross product
    Vector3 cross(const Vector3 &o) const
    {
        return Vector3(
            y * o.z - z * o.y,
            z * o.x - x * o.z,
            x * o.y - y * o.x);
    }

    // Length and normalization
    flt length() const { return std::sqrt(x * x + y * y + z * z); }
    Vector3 normalized() const
    {
        flt len = length();
        return (len > 0) ? (*this) / len : Vector3();
    }
    void normalize()
    {
        flt len = length();
        if (len > 0)
        {
            x /= len;
            y /= len;
            z /= len;
        }
    }
};

// Simple 4x4 matrix class for homogeneous transforms
struct Matrix4x4
{
    flt m[4][4];

    // Constructor initializes to identity
    Matrix4x4() { setIdentity(); }

    // Set this matrix to identity
    void setIdentity()
    {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                m[i][j] = (i == j ? 1.0f : 0.0f);
    }

    // Return identity
    static Matrix4x4 identity() { return Matrix4x4(); }

    // Matrix multiplication
    Matrix4x4 operator*(const Matrix4x4 &o) const
    {
        Matrix4x4 r;
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                r.m[i][j] = 0.0f;
                for (int k = 0; k < 4; ++k)
                {
                    r.m[i][j] += m[i][k] * o.m[k][j];
                }
            }
        }
        return r;
    }

    //overload the == operator
    bool operator==(const Matrix4x4 &o) const
    {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                if (m[i][j] != o.m[i][j])
                    return false;
        return true;
    }

    // Transform a 3D point (with homogeneous w=1), returns Cartesian vector
    Vector3 multiplyPoint(const Vector3 &v) const
    {
        flt x = m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3];
        flt y = m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3];
        flt z = m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3];
        flt w = m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3];
        if (w != 0.0f && w != 1.0f)
        {
            x /= w;
            y /= w;
            z /= w;
        }
        return Vector3(x, y, z);
    }

    // Transpose
    Matrix4x4 transposed() const
    {
        Matrix4x4 r;
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                r.m[i][j] = m[j][i];
        return r;
    }

    // Create translation matrix
    static Matrix4x4 createTranslation(flt tx, flt ty, flt tz)
    {
        Matrix4x4 r;
        r.setIdentity();
        r.m[0][3] = tx;
        r.m[1][3] = ty;
        r.m[2][3] = tz;
        return r;
    }

    // Create scaling matrix
    static Matrix4x4 createScale(flt sx, flt sy, flt sz)
    {
        Matrix4x4 r;
        r.setIdentity();
        r.m[0][0] = sx;
        r.m[1][1] = sy;
        r.m[2][2] = sz;
        return r;
    }

    static Point3D applyRodriguesFormula(Point3D x, Point3D a, double rad) 
    {   
        
        return x*cos(rad)+a*(a*x)*(1-cos(rad))+(a^x)*sin(rad);
    }

    // Rodrigues rotation (vector form)
    static Matrix4x4 createRotation(flt angleDeg, flt ax, flt ay, flt az) {
        flt rad = angleDeg * (PI/180.0f);
        // Axis
        Vector3 k(ax, ay, az);
        k.normalize();
        // Lambda: apply Rodrigues to v
        auto Rv = [&](const Vector3& v) {
            flt c = cos(rad);
            flt s = sin(rad);
            return v*c
                 + k.cross(v)*s
                 + k*(k.dot(v)*(1-c));
        };
        // Rotate basis
        Vector3 e1 = Rv({1,0,0});
        Vector3 e2 = Rv({0,1,0});
        Vector3 e3 = Rv({0,0,1});
        Matrix4x4 R;
        R.setIdentity();
        R.m[0][0]=e1.x; R.m[1][0]=e1.y; R.m[2][0]=e1.z;
        R.m[0][1]=e2.x; R.m[1][1]=e2.y; R.m[2][1]=e2.z;
        R.m[0][2]=e3.x; R.m[1][2]=e3.y; R.m[2][2]=e3.z;
        return R;
    }

    // Create a view matrix using eye, look, up
    static Matrix4x4 createView(const Point3D &eye, const Point3D &look, const Point3D &up)
    {
        Vector3 e(eye.x, eye.y, eye.z);
        Vector3 l(look.x, look.y, look.z);
        Vector3 uV(up.x, up.y, up.z);
        Vector3 f = (l - e).normalized();      // forward
        Vector3 rV = f.cross(uV).normalized(); // right
        Vector3 u_ = rV.cross(f);              // true up
        // Translation to origin
        Matrix4x4 T = createTranslation(-eye.x, -eye.y, -eye.z);
        // Rotation
        Matrix4x4 R;
        R.setIdentity();
        R.m[0][0] = rV.x;
        R.m[0][1] = rV.y;
        R.m[0][2] = rV.z;
        R.m[1][0] = u_.x;
        R.m[1][1] = u_.y;
        R.m[1][2] = u_.z;
        R.m[2][0] = -f.x;
        R.m[2][1] = -f.y;
        R.m[2][2] = -f.z;
        return R * T;
    }

    // Perspective projection matrix
    static Matrix4x4 createPerspective(flt fovYdeg, flt aspect, flt nearP, flt farP)
    {
        // Convert fovY to radians and compute frustum extents
        flt fovYrad = fovYdeg * (PI / 180.0f);
        flt t = nearP * std::tan(fovYrad / 2.0f);
        flt fovXdeg = fovYdeg * aspect;
        flt fovXrad = fovXdeg * (PI / 180.0f);
        flt r = nearP * std::tan(fovXrad / 2.0f);

        Matrix4x4 P; // zero-initialize then set
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                P.m[i][j] = 0;
        P.m[0][0] = nearP / r;
        P.m[1][1] = nearP / t;
        P.m[2][2] = -(farP + nearP) / (farP - nearP);
        P.m[2][3] = -2 * farP * nearP / (farP - nearP);
        P.m[3][2] = -1;
        return P;
    }
};
