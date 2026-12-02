#include <Wire.h>
#include <random>
#include <SparkFunISL29125.h>

class LightSensor : public SFE_ISL29125 {
public:

  LightSensor(bool sim) : simulation(sim) {
    if (!sim) {
      init();
    }
  }

  double getLux() {
    if (!simulation) {
      unsigned int red = readRed();
      unsigned int green = readGreen();
      unsigned int blue = readBlue();

      double rLux = (red / MAX_COUNT) * RANGE;
      double gLux = (green / MAX_COUNT) * RANGE;
      double bLux = (blue / MAX_COUNT) * RANGE;

      return (0.2126 * rLux) + (0.7152 * gLux) + (0.0722 * bLux);
    }

    return randomDouble();
  }

private:
  double randomDouble() {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dist(1, 1000);
    return dist(gen);
  }

  bool simulation;
  double MAX_COUNT = 65535.0;
  double RANGE = 10000.0;
};
