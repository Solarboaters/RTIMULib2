#include "RTIMULib.h"
#include "IMUDrivers/RTIMUNull.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

// Exercise the real injection and fusion paths, with no physical sensor.
int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    const int fusion = std::atoi(argv[1]);
    const std::string scenario(argv[2]);
    RTIMUSettings settings("external-imu-test");
    settings.m_fusionType = fusion;
    settings.m_compassAdjDeclination = 0;
    settings.m_accelCalValid = false;
    settings.m_compassCalValid = false;
    settings.m_compassCalEllipsoidValid = false;
    settings.m_axisRotation = 0;
    RTIMUNull imu(&settings);
    if (!imu.IMUInit()) return 2;
    // A null sensor has no valid readings until a complete sample is supplied.
    // Explicitly initialize the data to avoid relying on uninitialized flags.
    RTIMU_DATA empty = {};
    imu.setIMUData(empty);
    imu.setCompassEnable(scenario != "disabled");

    unsigned long long timestamp = 1000000;
    if (scenario == "correction") {
        imu.setExtIMUData(0, 0, 0, 0, 0, 1, 50, 0, 0, timestamp);
        timestamp += 10000;
    }
    // A horizontal field along +Y implies a -90 degree heading.
    const int samples = scenario == "initial" ? 1 : 1000;
    for (int i = 0; i < samples; ++i, timestamp += 10000)
        imu.setExtIMUData(0, 0, 0, 0, 0, 1, 0, 50, 0, timestamp);

    const RTIMU_DATA data = imu.getIMUData();
    const double expected = scenario == "disabled" ? 0 : -std::acos(-1.0) / 2;
    const double yaw = data.fusionPose.z();
    std::cout << "fusion=" << fusion << " scenario=" << scenario
              << " yaw=" << yaw << " expected=" << expected << std::endl;
    if (!data.fusionPoseValid || !std::isfinite(yaw) ||
        std::fabs(yaw - expected) > 0.02) return 1;
    if (scenario != "disabled" &&
        (!data.gyroValid || !data.accelValid || !data.compassValid)) return 1;
    return 0;
}
