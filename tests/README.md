# External IMU injection regression

From the repository root:

```
cmake -S tests -B build/injection
cmake --build build/injection -j2
ctest --test-dir build/injection --output-on-failure
```

Requires a C++11 compiler and CMake. This builds and links the production
library; nothing is installed. Each case uses its own build-directory settings
file and the real null sensor, so no hardware is opened. Sensor validity starts
false explicitly because the null driver's initialization does not initialize
those flags.

The tests feed complete stationary 9-axis samples through `setExtIMUData` and
check the resulting heading for Kalman4 and RTQF: first sample, correction from
an earlier north heading, and a control with compass correction disabled.
They validate software fusion only, not transport latency, calibration accuracy
or steering performance on a vessel.
