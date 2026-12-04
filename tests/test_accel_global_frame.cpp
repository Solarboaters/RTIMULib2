#include "RTFusion.h"
#include <cmath>
#include <iostream>
#include <string>

// Only supply the pose fixture; exercise the production rotation method.
class PosedFusion : public RTFusion {
public:
    explicit PosedFusion(const RTQuaternion& pose) { m_fusionQPose = pose; }
};

int main(int argc, char **argv)
{
    if (argc != 2) return 2;
    const std::string name(argv[1]);
    const RTFLOAT c = std::sqrt(0.5);
    RTQuaternion pose(1, 0, 0, 0);
    RTVector3 input(1, 2, 3), expected(1, 2, 3);
    if (name == "yaw") {
        pose = RTQuaternion(c, 0, 0, c);
        input = RTVector3(1, 0, 0);
        expected = RTVector3(0, 1, 0);
    } else if (name == "roll_gravity") {
        pose = RTQuaternion(c, c, 0, 0);
        input = RTVector3(0, 1, 0);
        expected = RTVector3(0, 0, 1);
    } else if (name == "pitch_gravity") {
        pose = RTQuaternion(c, 0, c, 0);
        input = RTVector3(-1, 0, 0);
        expected = RTVector3(0, 0, 1);
    } else if (name == "roll_acceleration") {
        pose = RTQuaternion(c, c, 0, 0);
        expected = RTVector3(1, -3, 2);
    } else if (name != "identity") return 2;

    PosedFusion fusion(pose);
    RTVector3 result = fusion.getAccelGlobalFrame(input);
    for (int axis = 0; axis < 3; ++axis) {
        std::cout << name << " axis=" << axis << " result=" << result.data(axis)
                  << " expected=" << expected.data(axis) << std::endl;
        if (!std::isfinite(result.data(axis)) ||
            std::fabs(result.data(axis) - expected.data(axis)) > 1e-5) return 1;
    }
    return 0;
}
