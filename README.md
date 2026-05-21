# Temperature and Humidity Sensor
## Road map:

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



## Building with Docker (Recommended)

For a fast and reproducible setup, it is recommended to build and run the project using Docker. This avoids the need to install build tools and dependencies directly on your system.

### 1. Build the Docker image

```sh
docker build -t ths-project .
```

### 2. Build and run the application inside Docker

You can use the following command to build (and run) within a container:

```sh
docker run --rm -it -v $(pwd):/src -w /src ths-project
```

This assumes your `Dockerfile` sets up CMake and a C compiler. Adjust paths as needed.

---

## Alternative: Using bpm or CMake Directly

If you prefer working outside Docker, you can build the project directly:

- Using [bpm (Build Project Manager)](./docs/HowToStart/bpm.md):  
  Run the Python-based CLI tool for configuration and building.
- Using plain [CMake](./docs/HowToStart/cmake.md):  
  Invoke standard CMake presets and commands as documented.

See the [HowToStart](./docs/HowToStart/) directory for step-by-step instructions on both methods.



## License

This project is licensed under the [MIT License](./LICENSE). Please read the LICENSE file for details.




