#include "../include/logger.hpp"

#include <iomanip>
#include <iostream>

void print_section_header(const std::string& title)
{
  std::cout << "========== " << title << " ==========\n";
}

void print_aim_result(const ArmorTarget& target, const Point3D& predicted_pos,
                      const AimCommand& cmd)
{
  std::cout << std::fixed << std::setprecision(2);
  std::cout << "[" << target.name << "] "
            << "当前=" << format_point(target.pos)
            << " -> 预测=" << format_point(predicted_pos) << " | dist=" << cmd.distance
            << "m"
            << ", yaw=" << cmd.yaw_deg << "deg"
            << ", pitch=" << cmd.pitch_deg << "deg"
            << " | " << (cmd.fire_ready ? "FIRE" : "HOLD") << "\n";
}
