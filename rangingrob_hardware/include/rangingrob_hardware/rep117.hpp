#ifndef RANGINGROB_HARDWARE__REP117_HPP_
#define RANGINGROB_HARDWARE__REP117_HPP_

#include <cmath>
#include <limits>

namespace rangingrob_hardware
{

// Plage du Sharp GP2Y0A51SK0F
constexpr double SHARP_MIN_RANGE_M = 0.02;
constexpr double SHARP_MAX_RANGE_M = 0.15;

// Convention de sensor_msgs/Range (REP 117) :
//   +inf : rien dans la portee du capteur
//   -inf : obstacle plus pres que la portee minimale
//   NaN  : mesure invalide, ou pas encore de mesure
inline double to_rep117(double value, double min_range, double max_range)
{
  if (std::isnan(value)) {
    return value;
  }
  if (value > max_range) {
    return std::numeric_limits<double>::infinity();
  }
  if (value < min_range) {
    return -std::numeric_limits<double>::infinity();
  }
  return value;
}

}  // namespace rangingrob_hardware

#endif  // RANGINGROB_HARDWARE__REP117_HPP_
