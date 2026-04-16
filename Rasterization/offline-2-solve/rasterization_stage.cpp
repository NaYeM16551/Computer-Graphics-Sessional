// ===============================
// File: rasterization_stage.cpp
// ===============================
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
#include <cmath>
#include "math.cpp"         // For Point3D and triangle
#include "bitmap_image.hpp" // Your bitmap image library
using namespace std;

// Linear interpolation helper
inline flt lerp(flt v0, flt v1, flt t)
{
    return v0 + t * (v1 - v0);
}

// Main rasterization function for one triangle on the Z-buffer and image
void rasterizeTriangle(const Triangle &tri,
                       flt dx, flt dy,
                       flt leftX, flt topY,
                       flt zMin, flt zMax,
                       vector<vector<flt>> &zBuffer,
                       bitmap_image &image, flt rightX, flt bottomY)
{
    // Step 1: Find bounding box of triangle in world coordinates
    flt minX = min({tri.points[0].x, tri.points[1].x, tri.points[2].x});
    flt maxX = max({tri.points[0].x, tri.points[1].x, tri.points[2].x});
    flt minY = min({tri.points[0].y, tri.points[1].y, tri.points[2].y});
    flt maxY = max({tri.points[0].y, tri.points[1].y, tri.points[2].y});

    // Step 2: Clip bounding box to viewport
    minX = max(minX, leftX);
    maxX = min(maxX, rightX);

    minY = max(minY, bottomY);
    maxY = min(maxY, topY);

    // Step 3: Calculate pixel rows (scanlines) to process
    int startY = (int)round((topY - minY) / dy);
    int endY = (int)round((topY - maxY) / dy);

    int numRows = (int)zBuffer.size();
    startY = max(0, min(startY, numRows - 1));
    endY = max(0, min(endY, numRows - 1));

    // Loop over each scanline from top (endY) to bottom (startY)
    for (int row = endY; row <= startY; ++row)
    {
        flt scanlineY = topY - row * dy; // World y coordinate of this scanline

        vector<flt> xIntersections;
        vector<flt> zIntersections;

        // Step 4: Find intersections of scanline with each triangle edge
        for (int i = 0; i < 3; ++i)
        {
            int j = (i + 1) % 3;
            flt y0 = tri.points[i].y;
            flt y1 = tri.points[j].y;

            if (fabs(y0 - y1) < 1e-12)
                continue; // Ignore horizontal edges

            // Check if scanlineY crosses between y0 and y1
            if ((scanlineY >= min(y0, y1)) && (scanlineY <= max(y0, y1)))
            {
                flt t = (scanlineY - y0) / (y1 - y0);
                flt x = lerp(tri.points[i].x, tri.points[j].x, t);
                flt z = lerp(tri.points[i].z, tri.points[j].z, t);
                xIntersections.push_back(x);
                zIntersections.push_back(z);
            }
        }

        // If less than two intersections, nothing to fill on this scanline
        if (xIntersections.size() < 2)
            continue;

        // Step 5: Clip x intersections to viewport horizontally
        for (size_t k = 0; k < 2; ++k)
        {
            if (xIntersections[k] < minX)
                xIntersections[k] = minX;
            if (xIntersections[k] > maxX)
                xIntersections[k] = maxX;
        }

        // Step 6: Adjust z values for clipped x's (linear interpolation)
        flt origX0 = xIntersections[0], origX1 = xIntersections[1];
        flt origZ0 = zIntersections[0], origZ1 = zIntersections[1];

        // Recalculate z after clipping
        zIntersections[0] = origZ1 - (origZ1 - origZ0) * (origX1 - xIntersections[0]) / (origX1 - origX0);
        zIntersections[1] = origZ1 - (origZ1 - origZ0) * (origX1 - xIntersections[1]) / (origX1 - origX0);

        // Step 7: Sort intersections so left < right
        if (xIntersections[0] > xIntersections[1])
        {
            swap(xIntersections[0], xIntersections[1]);
            swap(zIntersections[0], zIntersections[1]);
        }

        // Step 8: Calculate pixel column indices
        int startX = (int)round((xIntersections[0] - leftX) / dx);
        int endX = (int)round((xIntersections[1] - leftX) / dx);

        // **CLAMP** the column indices into [0, numCols-1]
        int numCols = (int)zBuffer[0].size();
        startX = max(0, min(startX, numCols - 1));
        endX = max(0, min(endX, numCols - 1));

        // Step 9: Loop over pixels horizontally and fill
        for (int col = startX; col <= endX; ++col)
        {
            flt pixelX = leftX + col * dx;

            // Interpolate z at pixel center
            flt t = (xIntersections[1] - xIntersections[0]) > 1e-12 ? (pixelX - xIntersections[0]) / (xIntersections[1] - xIntersections[0]) : 0.0;
            flt zPixel = lerp(zIntersections[0], zIntersections[1], t);

            // Skip if behind near plane
            if (zPixel < zMin)
                continue;

            assert(row >= 0 && row < (int)zBuffer.size());
            assert(col >= 0 && col < (int)zBuffer[0].size());

            // Update Z-buffer and pixel if closer
            if (zPixel < zBuffer[row][col])
            {
                zBuffer[row][col] = zPixel;
                image.set_pixel(col, row, tri.rgb[0], tri.rgb[1], tri.rgb[2]);
            }
        }
    }
}

// Main function to run Stage 4
void runRasterizationStage(const string &configFile,
                           const string &stage3File,
                           const string &zBufferFile,
                           const string &outputImageFile)
{
    ifstream configIn(configFile);
    if (!configIn)
    {
        cerr << "Error opening config file\n";
        return;
    }

    int screenWidth, screenHeight;
    flt boxLeft, boxDown;
    flt zMin, zMax;

    // Read screen size, viewport and depth clipping params
    configIn >> screenWidth >> screenHeight;
    configIn >> boxLeft >> boxDown;
    configIn >> zMin >> zMax;
    configIn.close();

    flt boxRight = -boxLeft;
    flt boxUp = -boxDown;

    flt dx = (boxRight - boxLeft) / screenWidth;
    flt dy = (boxUp - boxDown) / screenHeight;

    flt topY = boxUp - dy / 2.0;    // Center of top-left pixel in world coordinates
    flt leftX = boxLeft + dx / 2.0; // Center of leftmost pixel
    double bottomY = boxDown + dy / 2;
    double rightX = boxRight - dx / 2;

    // Initialize Z-buffer with farthest depth
    vector<vector<flt>> zBuffer(screenHeight, vector<flt>(screenWidth, zMax));

    // Initialize image to black
    bitmap_image image(screenWidth, screenHeight);
    for (int y = 0; y < screenHeight; ++y)
        for (int x = 0; x < screenWidth; ++x)
            image.set_pixel(x, y, 0, 0, 0);

    // Open stage3.txt with projected triangles
    ifstream fin(stage3File);
    if (!fin)
    {
        cerr << "Error opening stage3 file\n";
        return;
    }

    while (true)
    {
        Point3D p1, p2, p3;
        if (!(fin >> p1 >> p2 >> p3))
            break;

        Triangle tri(p1, p2, p3);

        rasterizeTriangle(tri, dx, dy, leftX, topY, zMin, zMax, zBuffer, image, rightX, bottomY);
    }
    fin.close();

    // Write final Z-buffer depths to text file
    ofstream zOut(zBufferFile);
    for (int y = 0; y < screenHeight; ++y)
    {
        for (int x = 0; x < screenWidth; ++x)
        {
            if (zBuffer[y][x] < zMax)
                zOut << fixed << setprecision(6) << zBuffer[y][x] << "\t";
            // else
            //     zOut << "\t";
        }
        zOut << "\n";
    }
    zOut.close();

    // Save output bitmap image
    image.save_image(outputImageFile);
    image.clear(); // Clear image data to free memory

    // Clean up
    zBuffer.clear();
    zBuffer.shrink_to_fit();
}
