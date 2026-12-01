#ifndef RM_IO_DATA_LOADER_HPP
#define RM_IO_DATA_LOADER_HPP

#include <string>
#include <vector>

#include "../../common/include/types.hpp"

std::vector<ArmorTarget> load_targets(const std::string& file_path);

#endif
