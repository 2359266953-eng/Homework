#ifndef RM_IO_LOGGER_HPP
#define RM_IO_LOGGER_HPP

#include <string>

#include "../../common/include/types.hpp"

void print_section_header(const std::string& title);
void print_aim_result(const ArmorTarget& target, const Point3D& predicted_pos,
                      const AimCommand& cmd);

#endif
