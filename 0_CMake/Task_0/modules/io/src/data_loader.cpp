#include "../include/data_loader.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

std::vector<ArmorTarget> load_targets(const std::string& file_path)
{
  std::vector<ArmorTarget> targets;
  std::ifstream fin(file_path.c_str());
  if (!fin.is_open())
  {
    std::cerr << "[ERROR] 无法打开数据文件: " << file_path
              << " (请检查当前目录与文件路径)\n";
    return targets;
  }

  std::string line;
  while (std::getline(fin, line))
  {
    if (line.empty() || line[0] == '#')
    {
      continue;
    }
    std::istringstream iss(line);
    ArmorTarget t;
    if (iss >> t.name >> t.pos.x >> t.pos.y >> t.pos.z >> t.vel.x >> t.vel.y >> t.vel.z)
    {
      targets.push_back(t);
    }
  }
  return targets;
}
