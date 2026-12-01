#ifndef RM_COMMON_TYPES_HPP
#define RM_COMMON_TYPES_HPP

#include <string>

struct Point3D
{
  double x;
  double y;
  double z;
};

struct ArmorTarget
{
  std::string name;
  Point3D pos;
  Point3D vel;
};

struct AimCommand
{
  double yaw_deg;
  double pitch_deg;
  double distance;
  bool fire_ready;
};

std::string format_point(const Point3D& p);

#endif
