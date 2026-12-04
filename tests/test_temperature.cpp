#include "IMUDrivers/RTHumidityICM20948.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>

static uint16_t register_value;
static int reads;
static int failed_read;

// Replace only the bus boundary. The actual shared-library driver, settings,
// and conversion run unchanged. Any attempt to open hardware aborts the test.
bool RTIMUHal::HALOpen()
{
    std::cerr << "Unexpected hardware access" << std::endl;
    std::abort();
}

bool RTIMUHal::HALRead(unsigned char address, unsigned char reg,
                      unsigned char length, unsigned char *data, const char *)
{
    ++reads;
    if (address != 0x69 || length != 1 || reads > 2 ||
        reg != (reads == 1 ? 0x39 : 0x3a)) {
        std::cerr << "Unexpected register read" << std::endl;
        std::abort();
    }
    if (reads == failed_read) return false;
    *data = reads == 1 ? register_value >> 8 : register_value & 0xff;
    return true;
}

int main(int argc, char **argv)
{
    if (argc != 4) return 2;
    const int raw = std::atoi(argv[1]);
    const double expected = std::atof(argv[2]);
    failed_read = std::atoi(argv[3]);
    register_value = static_cast<uint16_t>(raw);
    RTIMUSettings settings("temperature-test");
    settings.m_I2CSlaveAddress = 0x69;
    RTHumidityICM20948 sensor(&settings);
    if (!sensor.humidityInit()) return 2;
    RTIMU_DATA data = {};
    const bool ok = sensor.humidityRead(data);
    if (failed_read)
        return !ok && reads == failed_read ? 0 : 1;
    std::cout << "raw=" << raw << " temperature=" << data.temperature
              << " expected=" << expected << " reads=" << reads << std::endl;
    return ok && reads == 2 && data.temperatureValid && !data.humidityValid &&
        std::isfinite(data.temperature) &&
        std::fabs(data.temperature - expected) < 0.001 ? 0 : 1;
}
