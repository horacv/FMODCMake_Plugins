### Tests Directory

This directory contains unit tests for the project.\
Tests are written using the [doctest](https://github.com/doctest/doctest) C++ testing framework and integrated with CMake/CTest.

Tests are disabled by default during standard plugin builds.

#### Layout of the tests directory

```
tests/
├── CMakeLists.txt              # Test executable configuration and CTest discovery
├── libs/
│   └── doctest/                # doctest testing framework
├── tests_main.cpp              # Test entry point and test helper utilities
└── tests_ans_dsp_common.cpp    # Unit tests for ans_dsp_common.hpp
```

#### Test Files

| File | Description |
|---|---|
| `tests_main.cpp` | Test executable entry point (`DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN`) and shared helper functions (e.g. `approx_relative`). |
| `tests_ans_dsp_common.cpp` | Unit tests for `ans_dsp_common.hpp` (dB/linear conversions, known anchors, roundtrips, and monotonicity sweeps). |

#### Building and Running Tests

To compile and run tests, enable the `FMOD_PLUGINS_BUILD_TESTS` CMake option:

1. **Configure CMake with tests enabled:**
   ```bash
   cmake -B build/debug -DCMAKE_BUILD_TYPE=Debug -DFMOD_PLUGINS_BUILD_TESTS=ON
   ```

2. **Build the test target:**
   ```bash
   cmake --build build/debug --target tests
   ```

3. **Run tests via CTest:**
   ```bash
   ctest --test-dir build/debug --output-on-failure
   ```

4. **Or run the test binary directly:**
   ```bash
   # On macOS / Linux:
   ./build/debug/tests/tests

   # On Windows (Multi-config / Visual Studio):
   .\build\debug\tests\Debug\tests.exe
   ```

#### Adding New Tests

1. Create a new test source file in `tests/` (e.g. `tests_ans_dsp_new_feature.cpp`).
2. Include `<doctest.h>` and any necessary project headers.
3. Add test cases using `TEST_SUITE`, `TEST_CASE`, and `SUBCASE`.
4. Register the new `.cpp` file in `tests/CMakeLists.txt` under `add_executable(tests ...)`.
5. Rebuild and run the tests.
