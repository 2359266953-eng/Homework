#include <iostream>
#include <string>
#include <vector>

#include "../../modules/common/include/math_utils.hpp"
#include "../../modules/io/include/data_loader.hpp"
#include "../../modules/io/include/logger.hpp"
#include "../../modules/solver/include/ballistic.hpp"
#include "../../modules/solver/include/predictor.hpp"

int main(int argc, char* argv[])
{
  const std::string data_path = (argc > 1) ? argv[1] : "data/targets.txt";
  const double bullet_speed = 25.0;

  print_section_header("RM Aim Pipeline Runner");
  const std::vector<ArmorTarget> targets = load_targets(data_path);
  if (targets.empty())
  {
    return 1;
  }

  for (const auto& target : targets)
  {
    const double rough_dt = calc_distance_3d(target.pos) / bullet_speed;
    const Point3D pred = predict_position(target, rough_dt);
    const AimCommand cmd = solve_ballistic(pred, bullet_speed);
    print_aim_result(target, pred, cmd);
  }
  return 0;
}
