# Earth-frame acceleration checks

```
cmake -S tests -B build/earth-frame
cmake --build build/earth-frame -j2
ctest --test-dir build/earth-frame --output-on-failure
```

Requires CMake and a C++11 compiler. The executable links the real library and
tests `RTFusion::getAccelGlobalFrame` with supplied unit-quaternion poses:
identity, positive 90-degree yaw, gravity under 90-degree roll and pitch,
and a general acceleration vector under roll. Expected vectors are specified
independently, without using the library's rotation code to compute them.

These are mathematical unit checks, not validation of the pose estimator,
Python binding, calibration or physical sensors. No device is opened or
software installed.
