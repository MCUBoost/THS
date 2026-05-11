# Temperature and Humidity Sensor
## Road map:
- [ ] Base Project Structure 
- [x] Base Project Structure
    - CMake-based build system
    - `app/` directory with main application code
    - Modular source/header layout
- [ ] Mock Temperature and Humidity Sensor
    - Create a mock sensor module to simulate THS readings (temperature/humidity)
- [ ] Simple Application Scenario
    - Application initializes the sensor and outputs sample readings to stdout
    - Demonstrate processing and printing mock sensor data
- [ ] Unit Tests
    - Add test cases for mock sensor
    - Test application logic for reading and interpreting sensor data

---

## Project Structure

```
.
├── app/
│   ├── app.c
│   ├── app.h
├── main.c
├── CMakeLists.txt
└── CMakePresets.json
```

- `app/`: Contains the application logic (init, run, sensor interface)
- `main.c`: Entry point of the program
- `CMakeLists.txt`: Build configuration
- `CMakePresets.json`: Preset build configurations

## Building the Project

This project uses **CMake** and **CMake Presets** for configuration and building. You can build the project with the following steps:

### Prerequisites

- [CMake](https://cmake.org/) (version 3.20 or newer recommended)
- A C compiler (e.g., gcc, clang)

### Build using CMake Presets

1. **Configure the project** (choose either Debug or Release preset):

   ```sh
   cmake --preset=Debug
   # or
   cmake --preset=Release
   ```

2. **Build the project**:

   ```sh
   cmake --build --preset=Debug
   # or
   cmake --build --preset=Release
   ```

3. **Run the application**:

   After building, the executable can be found in the corresponding preset's build directory (typically `build/`). For example:

   ```sh
   ./build/app
   ```

### Notes

- The project uses `CMakePresets.json` to provide portable, consistent build environments.
- You can inspect or modify configure/build presets in `CMakePresets.json` as needed.


## License

This project is licensed under the [MIT License](./LICENSE). Please read the LICENSE file for details.




