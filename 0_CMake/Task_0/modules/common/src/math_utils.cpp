#include "../include/math_utils.hpp"

#include <cmath>

double calc_distance_3d(const Point3D& p)
{
  return std::sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
}

double calc_horizontal_distance(const Point3D& p)
{
  return std::sqrt(p.x * p.x + p.y * p.y);
}

double rad_to_deg(double rad)
{
  const double kPi = 3.14159265358979323846;
  return rad * 180.0 / kPi;
}
