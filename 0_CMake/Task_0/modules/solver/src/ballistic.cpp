#include "../include/ballistic.hpp"

#include <cmath>

#include "../../common/include/math_utils.hpp"

AimCommand solve_ballistic(const Point3D& target_pos, double bullet_speed)
{
  if (bullet_speed <= 0.0)
  {
    bullet_speed = 25.0;
  }

  const double dist = calc_distance_3d(target_pos);
  const double horiz = calc_horizontal_distance(target_pos);
  const double flight_time = dist / bullet_speed;
  const double gravity_drop = 0.5 * 9.81 * flight_time * flight_time;
  const double compensated_z = target_pos.z + gravity_drop;

  AimCommand cmd;
  cmd.yaw_deg = rad_to_deg(std::atan2(target_pos.y, target_pos.x));
  cmd.pitch_deg = rad_to_deg(std::atan2(compensated_z, horiz));
  cmd.distance = dist;
  cmd.fire_ready = (dist <= 6.0);
  return cmd;
}
