## Using CMake and CMake Presets Directly

> **Recommendation:**  
> We strongly recommend using our `bpm` (Build Project Manager) tool for an easier and consistent project workflow.  
> However, if you prefer to use CMake and CMake Presets directly, follow the tutorial below.

---

### Prerequisites

- [CMake](https://cmake.org/) (version 3.20 or newer is recommended)
- A C compiler (e.g., gcc, clang)

### Step 1: Configure the Project

First, generate the build system using one of the available CMake Presets. The `CMakePresets.json` file at the project root describes the available presets (e.g., `Debug`, `Release`).

```sh
cmake --preset=Debug
# or for release build:
cmake --preset=Release
```

This command will configure your build directory according to the preset—for example, creating a `build/Debug/` or `build/Release/` folder with all necessary files.

### Step 2: Build the Project

To build your project, use the `--build` command with the same preset:

```sh
cmake --build --preset=Debug
# or
cmake --build --preset=Release
```

This compiles your sources and creates the output binaries in the corresponding build folder.

### Step 3: Run Your Application

After building, the executable (for example, `app`) will be located in the build directory. You can run it like so:

```sh
./build/Debug/app
# or
./build/Release/app
```

### Notes

- You can inspect and customize your presets in the `CMakePresets.json` file.
- If you encounter configuration errors, ensure you have all dependencies installed and that your compiler is available on your `PATH`.
- For more advanced CMake usage, see the [CMake Documentation](https://cmake.org/cmake/help/latest/manual/cmake.1.html).

---

**Summary:**  
For most users, the quickest start is with the `bpm` tool, which wraps these steps for you. But you are always free to use plain CMake commands and presets for manual or custom workflows.