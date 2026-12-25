// Wave 38 stl-vec-geom-w38
// All entries use // UNPROMOTED: / // UNPROMOTED_SYMBOL: only.
// No existing files or rebrew-functions.toml modified.

#include <cmath>
#include <limits>
#include <vector>
#include <QString>

struct GcodeFileInfo {
    int f00;
    int f04;
    int f08;
    int arr1[4];
    float arr2[4];
    float f2c;
    QString s30;
    QString s34;
    QString s38;
};

struct Vec2d {
    double x;
    double y;
};

// --- 1. std::vector<GcodeFileInfo>::_M_insert_aux<GcodeFileInfo>(iterator, GcodeFileInfo&&) ---
template void std::vector<GcodeFileInfo>::_M_insert_aux<GcodeFileInfo>(
    std::vector<GcodeFileInfo>::iterator, GcodeFileInfo &&);
// ADDRESS: FIRMWAREEXE 0x000b1cc4
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EE13_M_insert_auxIIS0_EEEvN9__gnu_cxx17__normal_iteratorIPS0_S2_EEDpOT_
static void _anchor_000b1cc4() {}

// --- 2. std::vector<GcodeFileInfo>::_M_insert_aux<const GcodeFileInfo&>(iterator, const GcodeFileInfo&) ---
template void std::vector<GcodeFileInfo>::_M_insert_aux<const GcodeFileInfo &>(
    std::vector<GcodeFileInfo>::iterator, const GcodeFileInfo &);
// ADDRESS: FIRMWAREEXE 0x000b21d4
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EE13_M_insert_auxIIRKS0_EEEvN9__gnu_cxx17__normal_iteratorIPS0_S2_EEDpOT_
static void _anchor_000b21d4() {}

// --- 3. Point_In_Polygon_2D(double, double, const std::vector<Vec2d>&) ---
static inline bool IsPointOnLine(double px0, double py0, double px1, double py1, double px2, double py2) {
    bool flag = false;
    double d1 = (px1 - px0) * (py2 - py0) - (px2 - px0) * (py1 - py0);
    if ((fabs(d1) < 1e-6) && ((px0 - px1) * (px0 - px2) <= 0) && ((py0 - py1) * (py0 - py2) <= 0)) {
        flag = true;
    }
    return flag;
}

static inline bool IsIntersect(double px1, double py1, double px2, double py2, double px3, double py3, double px4, double py4) {
    bool flag = false;
    double d = (px2 - px1) * (py4 - py3) - (py2 - py1) * (px4 - px3);
    if (d != 0) {
        double r = ((py1 - py3) * (px4 - px3) - (px1 - px3) * (py4 - py3)) / d;
        double s = ((py1 - py3) * (px2 - px1) - (px1 - px3) * (py2 - py1)) / d;
        if ((r >= 0) && (r <= 1) && (s >= 0) && (s <= 1)) {
            flag = true;
        }
    }
    return flag;
}

bool Point_In_Polygon_2D(double x, double y, const std::vector<Vec2d> &POL) {
    double minX = std::numeric_limits<double>::max();
    for (unsigned int i = 0; i < POL.size(); i++) {
        if (POL[i].x < minX) minX = POL[i].x;
    }
    double linePoint2x = minX - 10.0;
    int count = 0;
    for (unsigned int i = 0; i < POL.size() - 1; i++) {
        double cx1 = POL[i].x, cy1 = POL[i].y;
        double cx2 = POL[i + 1].x, cy2 = POL[i + 1].y;
        if (IsPointOnLine(x, y, cx1, cy1, cx2, cy2)) return true;
        if (fabs(cy2 - cy1) < 1e-6) continue;
        if (IsPointOnLine(cx1, cy1, x, y, linePoint2x, y)) {
            if (cy1 > cy2) count++;
        } else if (IsPointOnLine(cx2, cy2, x, y, linePoint2x, y)) {
            if (cy2 > cy1) count++;
        } else if (IsIntersect(x, y, linePoint2x, y, cx1, cy1, cx2, cy2)) {
            count++;
        }
    }
    return (count % 2) == 1;
}
// UNPROMOTED: FIRMWAREEXE 0x0024403c
// UNPROMOTED_SYMBOL: _Z19Point_In_Polygon_2DddRKSt6vectorI5Vec2dSaIS0_EE
