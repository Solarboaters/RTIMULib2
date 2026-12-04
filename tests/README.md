# Temperature conversion regression

On Linux with CMake and a C++11 compiler, from the repository root:

```
cmake -S tests -B build/temperature
cmake --build build/temperature -j2
ctest --test-dir build/temperature --output-on-failure
```

The executable links the actual shared library and calls
`RTHumidityICM20948::humidityRead`. Linux ELF symbol interposition replaces
only the HAL register-read boundary with two supplied bytes; an attempted
HALOpen aborts. Read counts verify that the fixture was used. Settings files
are created separately for each test inside the build directory. No sensor
is connected and nothing is installed.

The [TDK datasheet](https://product.tdk.com/system/files/dam/doc/product/sensor/mortion-inertial/imu/data_sheet/ds-000189-icm-20948-v1.5.pdf)
specifies a zero typical offset at 21 C, 333.87 counts/C (page 14), and the
temperature conversion (sections 8.30–8.31). Signed temperature samples are
also used by [SparkFun's ICM-20948 driver](https://github.com/sparkfun/SparkFun_ICM-20948_ArduinoLibrary/blob/main/src/util/ICM_20948_C.h).

Cases cover readings below/above the reference temperature, zero, the sign
boundary, and failure of either byte read. The signed extrema check encoding,
not physical operation outside the specified sensor temperature range.
This validates conversion and error returns only, not register-bank selection,
bus timing, initialization, sensor accuracy or calibration.
