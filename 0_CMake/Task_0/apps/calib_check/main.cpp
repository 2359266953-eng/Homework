#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "../../modules/common/include/math_utils.hpp"
#include "../../modules/io/include/data_loader.hpp"
#include "../../modules/io/include/logger.hpp"

int main(int argc, char* argv[])
{
  const std::string data_path = (argc > 1) ? argv[1] : "data/targets.txt";

  print_section_header("Target Data Sanity Check");
  const std::vector<ArmorTarget> targets = load_targets(data_path);
  if (targets.empty())
  {
    return 1;
  }

  double sum_dist = 0.0;
  std::cout << std::fixed << std::setprecision(2);
  for (std::size_t i = 0; i < targets.size(); ++i)
  {
    const double d = calc_distance_3d(targets[i].pos);
    sum_dist += d;
    std::cout << "Target #" << (i + 1) << " (" << targets[i].name
              << "): " << format_point(targets[i].pos) << ", dist=" << d << "m\n";
  }

  std::cout << "Total targets: " << targets.size()
            << ", avg distance: " << (sum_dist / targets.size()) << "m\n";
  return 0;
}
