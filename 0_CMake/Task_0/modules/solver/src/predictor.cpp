#include "../include/predictor.hpp"

Point3D predict_position(const ArmorTarget& target, double dt)
{
  Point3D pred;
  pred.x = target.pos.x + target.vel.x * dt;
  pred.y = target.pos.y + target.vel.y * dt;
  pred.z = target.pos.z + target.vel.z * dt;
  return pred;
}
