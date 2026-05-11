# Build Package Manager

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



## Installing and Using `bpm` (Build Package Manager)

### 1. Build a Standalone Executable with PyInstaller

First, use [PyInstaller](https://pyinstaller.org/) to convert your `bpm` Python script (`scripts/bpm.py`) into a standalone binary:

```sh
pyinstaller --onefile scripts/bpm.py --distpath dist
```

This creates a single-file executable in the `dist/` directory, named `bpm`.


### 2. Install the Executable

You have two main options for installing the `bpm` binary:

#### **Option A: User-Only Installation (Recommended)**

No `sudo` required; puts `bpm` in your user’s local bin directory.

```sh
mkdir -p ~/.local/bin
cp dist/bpm ~/.local/bin/
```

- **Ensure `~/.local/bin` is on your PATH**:  
  Many Linux distributions already include this directory on the `PATH` by default.
- **Check it**:
    ```sh
    echo $PATH
    ```
  If not present, add this line to your `~/.bashrc` or `.zshrc`:
    ```sh
    export PATH="$HOME/.local/bin:$PATH"
    ```

#### **Option B: System-Wide Installation (All Users, Requires root)**

Copy the binary to `/usr/local/bin`, making it available for all users (requires `sudo`):

```sh
sudo cp dist/bpm /usr/local/bin/
sudo chmod 755 /usr/local/bin/bpm
```

**Note:**  
It's best practice **not to install custom binaries to `/usr/bin`**; reserve that for OS-managed packages.

---

### 3. Verify Installation

Check that `bpm` is properly installed and on your `PATH`:

```sh
which bpm
bpm --help
```

If you get usage/help output, the tool is installed and ready to use.

---

## Usage Examples

Here are some common invocations for `bpm`:

- **Show help:**
  ```sh
  bpm --help
  ```

- **Show version:**
  ```sh
  bpm --version
  ```

- **Configure your project:**
  ```sh
  bpm --project IoT --config Debug
  ```

- **Build your project:**
  ```sh
  bpm --build Debug
  ```

You can combine flags as needed according to your workflow.

---

**Tip:**  
Whenever you update the Python source (`scripts/bpm.py`), simply re-run the `pyinstaller` command and repeat the copy step to update your installed CLI.

