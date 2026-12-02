#include <TMP119.h>
#include <random>

class TempSensor : public TMP119 {
  public:

  TempSensor(bool sim) : simulation(sim) {
    if (!sim) {
      init();
    }
  }

  float getTemperature() {
    if (!simulation) {
      read();
      return temperature();
    }

    return randomFloat();
  }

  private:
  
  bool simulation;

  float randomFloat() {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<float> dist(1, 1000);
    return dist(gen);
  }
};