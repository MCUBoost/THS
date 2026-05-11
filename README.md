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

## Python Virtual Environment Setup

For Python-related tooling (such as development scripts or utilities), it is recommended to use a virtual environment. Follow these steps to set up and activate a Python virtual environment, and install required dependencies:

1. **Create a virtual environment** (if you haven't already):

   ```sh
   python3 -m venv .venv
   ```

2. **Activate the virtual environment**:

   ```sh
   source .venv/bin/activate
   ```

   After activation, your prompt will be prefixed by `(.venv)` indicating you're using the environment.

3. **Create a `requirements.txt` file** (if it does not exist):

   ```sh
   touch requirements.txt
   ```

4. **Install the required Python packages**:

   ```sh
   pip install -r requirements.txt
   ```

   *(The `-r` flag tells `pip` to install all requirements listed in the file.)*

5. **Deactivate the virtual environment** (when done working):

   ```sh
   deactivate
   ```

**Tip:** Always activate your virtual environment before running Python scripts or installing additional packages for the project!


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




