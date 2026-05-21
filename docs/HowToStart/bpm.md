# Build Project Manager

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



## Installing and Using `bpm` (Build Project Manager)

### Quick install with `bpm_installer` (recommended)

The project includes an automated installer at `scripts/bpm_installer.sh`. It handles the full setup in one step:

1. Creates or reuses a Python virtual environment (`.venv`)
2. Installs dependencies from `requirements.txt`
3. Builds a standalone `bpm` binary with PyInstaller
4. Installs `bpm` to `/usr/local/bin` (system-wide, requires `sudo`)
5. Verifies the install by running `bpm --version`

**Prerequisites:** `python3`, `bash`, and `sudo` access (for the default system install).

From the project root:

```sh
bash scripts/bpm_installer.sh
```

You will be prompted for your password when the script installs to `/usr/local/bin`.

After a successful run, `bpm` should be available globally:

```sh
which bpm
bpm --version
```

Expected output:

```text
Build Project Manager 1.0
```

#### User-only install (no `sudo`)

To install under your home directory instead of system-wide:

```sh
BPM_INSTALL_USER=1 bash scripts/bpm_installer.sh
```

This places `bpm` in `~/.local/bin`. If `bpm` is not found afterward, add `~/.local/bin` to your `PATH` in `~/.bashrc` or `~/.zshrc`:

```sh
export PATH="$HOME/.local/bin:$PATH"
```

Then reload your shell:

```sh
source ~/.zshrc   # or source ~/.bashrc
```

#### Custom install directory

```sh
BPM_INSTALL_USER=1 BPM_INSTALL_DIR=/path/to/bin bash scripts/bpm_installer.sh
```

#### Updating `bpm`

Whenever you change `scripts/bpm.py` or `scripts/error_handler.py`, re-run the installer to rebuild and replace the installed binary:

```sh
bash scripts/bpm_installer.sh
```

---

### Manual installation

Use these steps if you prefer to install by hand or need to debug the build process.

#### 1. Build a Standalone Executable with PyInstaller

First, use [PyInstaller](https://pyinstaller.org/) to convert your `bpm` Python script (`scripts/bpm.py`) into a standalone binary:

```sh
source .venv/bin/activate
pip install -r requirements.txt
pyinstaller --onefile --paths scripts --name bpm scripts/bpm.py --distpath dist
```

This creates a single-file executable in the `dist/` directory, named `bpm`.


#### 2. Install the Executable

You have two main options for installing the `bpm` binary:

##### **Option A: System-Wide Installation (recommended for global `bpm` command)**

Copy the binary to `/usr/local/bin`, making it available for all users (requires `sudo`):

```sh
sudo install -m 755 dist/bpm /usr/local/bin/bpm
```

**Note:**  
It's best practice **not to install custom binaries to `/usr/bin`**; reserve that for OS-managed packages.

##### **Option B: User-Only Installation**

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

---

#### 3. Verify Installation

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
Whenever you update the Python source (`scripts/bpm.py`), re-run `bash scripts/bpm_installer.sh`, or repeat the manual `pyinstaller` and install steps above.

